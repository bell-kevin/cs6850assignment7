#include <fstream>
#include <chrono>
#include <string>
#include <random>
#include <vector>
#include <iostream>
#include <algorithm>
#ifdef _OPENMP
#include <omp.h>
#endif
#include <cmath>
using std::string;
using std::ios;
using std::ifstream;
using std::ofstream;
using std::vector;
using std::cout;
using std::endl;
const unsigned int N{ 100'000 };            // Number of bodies
const unsigned int WIDTH{ 10'000 };         // Simulation region size in meters
const float G = 6.674e-11f;
const float TIME_STEP = 10000.0f;
const float THETA = 0.5f;
struct TreeNode{
int childIndex{ -1 }; // Refers to the index in the quadtree array.
// For example, child index 9 means this node's 4 children exist at indexes 9, 10, 11, and 12 in the quadtree array.
// If the value is nonzero, then it's always true that (childIndex - 1) is a multiple of 4.
// -1 means it doesn't have a child (so this node is either internal or it doesn't exist in the quad tree).
int bodyIndex{ -1 }; // Refers to the index of the body array. For example, bodyIndex 5 means to refer to [5] of the bodies array
// Nonzero means this is an external node. -1 means this node is either an internal node or doesn't exist in the quad tree
int totalMass{ 0 }; // For internal nodes, this is the sum of all masses in tree node descedents. For external nodes, it's just that body's mass.
float centerOfMass_x{ 0.0 }; // For internal nodes this is the center of mass (x component) for all descedents. For external nodes it's the x position.
float centerOfMass_y{ 0.0 }; // For internal nodes this is the center of mass (y component) for all descedents. For external nodes it's the y position.
    float min_x{0};
    float max_x{0};
    float min_y{0};
    float max_y{0};
};
struct Body {
float position_x{ 0.0 }; // Where the body is. Any values less than 0 are set to 0. Values WIDTH or greater are set to WIDTH
float position_y{ 0.0 }; // Where the body is. Any values less than 0 are set to 0. Values WIDTH or greater are set to WIDTH
float velocity_x{ 0.0 }; // Current velocity in the x direction. This is updated only at the end of a timestep when its acceleration is found
float velocity_y{ 0.0 }; // Current velocity in the y direction. This is updated only at the end of a timestep when its acceleration is found
float acceleration_x{ 0.0 }; // Computed acceleration in the x direction. After using it to update the velocity and position, set back to 0 just to code defensively
float acceleration_y{ 0.0 }; // Computed acceleration in the y direction. After using it to update the velocity and position, set back to 0 just to code defensively
float mass {1.0}; // Assume all particles default to a mass of 1.
};
double duration(std::chrono::high_resolution_clock::time_point start, std::chrono::high_resolution_clock::time_point end)
{
return std::chrono::duration<double, std::milli>(end - start).count();
}

// Determine which quadrant a body belongs in relative to a node
int getQuadrant(const TreeNode& node, const Body& b) {
    float midX = (node.min_x + node.max_x) * 0.5f;
    float midY = (node.min_y + node.max_y) * 0.5f;
    int quad = 0;
    if (b.position_x >= midX) quad += 1;
    if (b.position_y >= midY) quad += 2;
    return quad;
}

void subdivide(unsigned nodeIndex, unsigned& treeSize, std::vector<TreeNode>& tree) {
    TreeNode& n = tree[nodeIndex];
    n.childIndex = treeSize;
    float midX = (n.min_x + n.max_x) * 0.5f;
    float midY = (n.min_y + n.max_y) * 0.5f;
    tree[treeSize++] = TreeNode{-1,-1,0,0,0,n.min_x,midX,n.min_y,midY};
    tree[treeSize++] = TreeNode{-1,-1,0,0,0,midX,n.max_x,n.min_y,midY};
    tree[treeSize++] = TreeNode{-1,-1,0,0,0,n.min_x,midX,midY,n.max_y};
    tree[treeSize++] = TreeNode{-1,-1,0,0,0,midX,n.max_x,midY,n.max_y};
}

void insertBody(unsigned nodeIndex, unsigned& treeSize, std::vector<TreeNode>& tree, const std::vector<Body>& bodies, unsigned bodyIndex) {
    TreeNode& node = tree[nodeIndex];
    if (node.bodyIndex == -1 && node.childIndex == -1 && node.totalMass == 0) {
        node.bodyIndex = bodyIndex;
        return;
    }
    if (node.childIndex == -1) {
        subdivide(nodeIndex, treeSize, tree);
        unsigned old = node.bodyIndex;
        node.bodyIndex = -1;
        if (old != (unsigned)-1)
            insertBody(node.childIndex + getQuadrant(node, bodies[old]), treeSize, tree, bodies, old);
    }
    insertBody(node.childIndex + getQuadrant(node, bodies[bodyIndex]), treeSize, tree, bodies, bodyIndex);
}

void computeMass(unsigned nodeIndex, std::vector<TreeNode>& tree, const std::vector<Body>& bodies) {
    TreeNode& node = tree[nodeIndex];
    if (node.childIndex == -1) {
        if (node.bodyIndex != -1) {
            const Body& b = bodies[node.bodyIndex];
            node.totalMass = b.mass;
            node.centerOfMass_x = b.position_x;
            node.centerOfMass_y = b.position_y;
        }
    } else {
        float m=0, cx=0, cy=0;
        for (int i=0;i<4;i++) {
            computeMass(node.childIndex + i, tree, bodies);
            TreeNode& c = tree[node.childIndex + i];
            m += c.totalMass;
            cx += c.centerOfMass_x * c.totalMass;
            cy += c.centerOfMass_y * c.totalMass;
        }
        node.totalMass = m;
        if (m > 0) {
            node.centerOfMass_x = cx / m;
            node.centerOfMass_y = cy / m;
        }
    }
}

void computeForce(unsigned nodeIndex, const std::vector<TreeNode>& tree, const std::vector<Body>& bodies, const Body& b, unsigned bodyIndex, float& ax, float& ay) {
    const TreeNode& node = tree[nodeIndex];
    if (node.totalMass == 0 || (node.bodyIndex == (int)bodyIndex && node.childIndex == -1)) return;

    float dx = node.centerOfMass_x - b.position_x;
    float dy = node.centerOfMass_y - b.position_y;
    float dist = std::sqrt(dx*dx + dy*dy) + 1e-5f;
    float s = node.max_x - node.min_x;

    if (node.childIndex == -1 || (s / dist) < THETA) {
        float a = G * node.totalMass / (dist * dist);
        ax += a * dx / dist;
        ay += a * dy / dist;
    } else {
        for (int i=0;i<4;i++) {
            computeForce(node.childIndex + i, tree, bodies, b, bodyIndex, ax, ay);
        }
    }
}
int main(int argc, char ** argv)
{
string filename = "space.bmp";
// Open File
ifstream fin(filename, ios::in | ios::binary);
if(!fin.is_open()) {
    cout << "File not opened" << endl;
    return -1;
}
// The first 14 bytes are the header, containing four values. Get those four values.
char header[2];
uint32_t filesize;
uint32_t dummy;
uint32_t offset;
fin.read(header, 2);
fin.read((char*)&filesize, 4);
fin.read((char*)&dummy, 4);
fin.read((char*)&offset, 4);
cout << "header: " << header[0] << header[1] << endl;
cout << "filesize: " << filesize << endl;
cout << "dummy " << dummy << endl;
cout << "offset: " << offset << endl;
int32_t sizeOfHeader;
int32_t width;
int32_t height;
fin.read((char*)&sizeOfHeader, 4);
fin.read((char*)&width, 4);
fin.read((char*)&height, 4);
cout << "The width: " << width << endl;
cout << "The height: " << height << endl;
uint16_t numColorPanes;
uint16_t numBitsPerPixel;
fin.read((char*)&numColorPanes, 2);
fin.read((char*)&numBitsPerPixel, 2);
cout << "The number of bits per pixel: " << numBitsPerPixel << endl;
if (numBitsPerPixel == 24) {
    cout << "This bitmap uses rgb, where the first byte is blue, second byte is green, third byte is red." << endl;
} else if (numBitsPerPixel == 8) {
    cout << "This bitmap appears to be a grayscale image with 8 bits per pixel" << endl;
}
// Jump to offset where the bitmap pixel data starts
fin.seekg(offset, ios::beg);
// Read the data part of the file
unsigned char* h_buffer = new unsigned char[filesize-offset];
fin.read((char*)h_buffer, filesize-offset);
std::chrono::high_resolution_clock::time_point start;
std::chrono::high_resolution_clock::time_point end;
if (numBitsPerPixel == 24) {
    cout << "The first pixel is located in the bottom left. Its blue/green/red values are ("
         << static_cast<int>(h_buffer[0]) << ", " << static_cast<int>(h_buffer[1]) << ", "
         << static_cast<int>(h_buffer[2]) << ")" << endl;
    cout << "The second pixel is to the right. Its blue/green/red values are ("
         << static_cast<int>(h_buffer[3]) << ", " << static_cast<int>(h_buffer[4]) << ", "
         << static_cast<int>(h_buffer[5]) << ")" << endl;
} else if (numBitsPerPixel == 8) {
    cout << "The first pixel is located in the bottom left. Its grayscale value is (" << static_cast<int>(h_buffer[0]) << ")" << endl;
    cout << "The second pixel is to the right. Its grayscale value is (" << static_cast<int>(h_buffer[1]) << ")" << endl;
}
// Create N bodies.d
vector<Body> bodies(N);
std::mt19937 generator (0); // Give the same seed every time, allows consistent results for verification.
std::uniform_real_distribution<float> distribution( 0, WIDTH-1 );
for (int i = 0; i < N; i++) {
bodies[i].position_x = distribution(generator);
bodies[i].position_y = distribution(generator);
// velocities were already initialized to zero
// accelerations were already initialized to zero
}
// Create the quad tree. Give it 5 * N size to account for empty nodes and buffer nodes.
// This quad tree acts as an array.
// If a node i has at least one child, then it will have 4 child spots reserved for it
// Those 4 child spots can be found between quadTree[quadTree[i].childIndex] to quadTree[quadTree[i].childIndex + 3]
vector<TreeNode> quadTree(5 * N);
// Start with the tree having a root and that's it The root is currently empty (it isn't internal or external).
unsigned int currentQuadTreeLength = 1;
// Start timing
start = std::chrono::high_resolution_clock::now();
unsigned int numSteps = 10;
for(unsigned int step = 0; step < numSteps; ++step) {
    cout << "Timestep " << step + 1 << " / " << numSteps << endl;
    currentQuadTreeLength = 1;
    quadTree[0] = TreeNode{-1,-1,0,0,0,0,(float)WIDTH,0,(float)WIDTH};

    for(size_t i=0;i<bodies.size();++i) {
        insertBody(0, currentQuadTreeLength, quadTree, bodies, i);
    }

    computeMass(0, quadTree, bodies);

#pragma omp parallel for schedule(dynamic)
    for(int i=0;i<(int)bodies.size();++i) {
        float ax=0, ay=0;
        computeForce(0, quadTree, bodies, bodies[i], i, ax, ay);
        bodies[i].acceleration_x = ax;
        bodies[i].acceleration_y = ay;
    }

    for(size_t i=0;i<bodies.size();++i) {
        bodies[i].velocity_x += bodies[i].acceleration_x * TIME_STEP;
        bodies[i].velocity_y += bodies[i].acceleration_y * TIME_STEP;
        bodies[i].position_x += bodies[i].velocity_x * TIME_STEP;
        bodies[i].position_y += bodies[i].velocity_y * TIME_STEP;
        bodies[i].acceleration_x = 0;
        bodies[i].acceleration_y = 0;
    }
    bodies.erase(std::remove_if(bodies.begin(), bodies.end(), [](const Body& b){
        return b.position_x < 0 || b.position_x >= WIDTH ||
               b.position_y < 0 || b.position_y >= WIDTH;
    }), bodies.end());
    }

    end = std::chrono::high_resolution_clock::now();
    printf("Time - %g ms\n", duration(start,end));
    // Write the bodies to the image
    for (size_t i = 0; i < bodies.size(); i++) {
        h_buffer[(int)bodies[i].position_x * width + (int)bodies[i].position_y] = 255;
        if (bodies[i].position_x > 1.0) {
            h_buffer[((int)bodies[i].position_x - 1) * width + (int)bodies[i].position_y] = 128;
        }
        if (bodies[i].position_x < width - 1) {
            h_buffer[((int)bodies[i].position_x + 1 ) * width + (int)bodies[i].position_y] = 128;
        }
        if (bodies[i].position_y > 1.0) {
            h_buffer[(int)bodies[i].position_x * width + (int)bodies[i].position_y-1] = 128;
        }
        if (bodies[i].position_y < width - 1) {
            h_buffer[(int)bodies[i].position_x * width + (int)bodies[i].position_y+1] = 128;
        }
    }

    string outputFile = "output.bmp";
    ofstream fout;
    fout.open(outputFile, ios::binary);
    fin.seekg(0, ios::beg);
    char* headers = new char[offset];
    fin.read(headers, offset);
    fout.seekp(0, ios::beg);
    fout.write(headers, offset);
    delete[] headers;
    fout.seekp(offset, ios::beg);
    for (int i = 0; i < filesize - offset; i++) {
        fout.put(h_buffer[i]);
    }
    fout.close();

    delete[] h_buffer;
    return 0;
}

