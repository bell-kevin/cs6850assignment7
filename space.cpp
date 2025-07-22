#include <fstream>
#include <chrono>
#include <string>
#include <random>
#include <vector>
#include <print>
using std::string;
using std::ios;
using std::ifstream;
using std::ofstream;
using std::vector;
using std::println;
const unsigned int N{ 100'000 }; // Number of bodies
const unsigned int WIDTH{ 10'000 }; // In meters
struct TreeNode{
int childIndex{ -1 }; // Refers to the index in the quadtree array.
// For example, child index 9 means this node's 4 children exist at indexes 9, 10, 11, and 12 in the quadtree array.
// If the value is nonzero, then it's always true that (childIndex - 1) is a multiple of 4.
// -1 means it doesn't have a child (so this node is either internal or it doesn't exist in the quad tree).
int bodyIndex{ -1 }; // Refers to the index of the body array. For example, bodyIndex 5 means to refer to [5] of the bodies array
// Nonzero means this is an external node. -1 means this node is either an internal node or doesn't exist in the quad tree
int totalMass{ 0 }; // For internal nodes, this is the sum of all masses in tree node descedents. For external nodes, it's just that body's mass.
float centerOfMass_x{ 0.0 }; // For internal nodex, this is the center of mass (x component) for all descedents. For external nodes, it's just the x
position.
float centerOfMass_y{ 0.0 }; // For internal nodex, this is the center of mass (y component) for all descedents. For external nodes, it's just the y
position.
};
struct Body {
float position_x{ 0.0 }; // Where the body is. Any values less than 0 are set to 0. Values WIDTH or greater are set to WIDTH
float position_y{ 0.0 }; // Where the body is. Any values less than 0 are set to 0. Values WIDTH or greater are set to WIDTH
float velocity_x{ 0.0 }; // Current velocity in the x direction. This is updated only at the end of a timestep when its acceleration is found
float velocity_y{ 0.0 }; // Current velocity in the y direction. This is updated only at the end of a timestep when its acceleration is found
float acceleration_x{ 0.0 }; // Computed acceleration in the x direction. After using it to update the velocity and position, set back to 0 just to code
defensively
float acceleration_y{ 0.0 }; // Computed acceleration in the y direction. After using it to update the velocity and position, set back to 0 just to code
defensively
float mass {1.0}; // Assume all particles default to a mass of 1.
};
double duration(std::chrono::high_resolution_clock::time_point start, std::chrono::high_resolution_clock::time_point end)
{
return std::chrono::duration<double, std::milli>(end - start).count();
}
int main(int argc, char ** argv)
{
{
string filename = "space.bmp";
// Open File
ifstream fin(filename, ios::in | ios::binary);
if(!fin.is_open()) {
println("File not opened");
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
println("header: {}{}", header[0], header[1]);
println("filesize: {}", filesize);
println("dummy {}", dummy);
println("offset: {}", offset);
int32_t sizeOfHeader;
int32_t width;
int32_t height;
fin.read((char*)&sizeOfHeader, 4);
fin.read((char*)&width, 4);
fin.read((char*)&height, 4);
println("The width: {}", width);
println("The height: {}", height);
uint16_t numColorPanes;
uint16_t numBitsPerPixel;
fin.read((char*)&numColorPanes, 2);
fin.read((char*)&numBitsPerPixel, 2);
println("The number of bits per pixel: {}", numBitsPerPixel);
if (numBitsPerPixel == 24) {
println("This bitmap uses rgb, where the first byte is blue, second byte is green, third byte is red.");
} else if (numBitsPerPixel == 8) {
println("This bitmap appears to be a grayscale image with 8 bits per pixel");
}
// Jump to offset where the bitmap pixel data starts
fin.seekg(offset, ios::beg);
// Read the data part of the file
unsigned char* h_buffer = new unsigned char[filesize-offset];
fin.read((char*)h_buffer, filesize-offset);
std::chrono::high_resolution_clock::time_point start;
std::chrono::high_resolution_clock::time_point end;
if (numBitsPerPixel == 24) {
println("The first pixel is located in the bottom left. Its blue/green/red values are ({}, {}, {})", h_buffer[0], h_buffer[1], h_buffer[2]);
println("The second pixel is to the right. Its blue/green/red values are ({}, {}, {})", h_buffer[3], h_buffer[4], h_buffer[5]);
} else if (numBitsPerPixel == 8) {
println("The first pixel is located in the bottom left. Its grayscale value is ({})", h_buffer[0]);
println("The second pixel is to the right. Its grayscale value is ({})", h_buffer[1]);
}
// Create N bodies.d
vector<Body> bodies(N);
std::mt19937 generator (0); // Give the same seed every time, allows consistent results for verification.
std::uniform_real_distribution<float> distribution( 0, WIDTH-1 );
int number = distribution(generator);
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
//TODO: While timestep isn't done
//TODO: Create host_quadTree tree from bodies, using approach discussed in class.
// TODO: Parallel for to calculate updated acceleration forces using Barnes-Hut.
// Store accumulated accelerations in the bodies array.
// Only use the quadtree as a read only resource, do not update it here
// TODO:
// Using new acceleration values, update each particle's velocity and position in the x and in the y positions.
// This doesn't necessarily need to be done in parallel
// Velocity += acceleration * time
// Position += velocity * time
//
end = std::chrono::high_resolution_clock::now();
printf("Time - %g ms\n", duration(start,end));
// Write the bodies to the image
for (unsigned int i = 0; i < N; i++) {
// draw the pixel
h_buffer[(int)bodies[i].position_x * WIDTH + (int)bodies[i].position_y] = 255;
// Add some grayer pixels on all four sides
if (bodies[i].position_x > 1.0) {
h_buffer[((int)bodies[i].position_x - 1) * WIDTH + (int)bodies[i].position_y] = 128;
}
if (bodies[i].position_x < WIDTH - 1) {
h_buffer[((int)bodies[i].position_x + 1 ) * WIDTH + (int)bodies[i].position_y] = 128;
}
if (bodies[i].position_y > 1.0) {
h_buffer[(int)bodies[i].position_x * WIDTH + (int)bodies[i].position_y-1] = 128;
}
if (bodies[i].position_y < WIDTH - 1) {
h_buffer[(int)bodies[i].position_x * WIDTH + (int)bodies[i].position_y+1] = 128;
}
}
//Print out to file output.bmp
string outputFile = "output.bmp";
ofstream fout;
fout.open(outputFile, ios::binary);
// Copy of the old headers into the new output
fin.seekg(0, ios::beg);
// Read the data part of the file
char* headers = new char[offset];
fin.read(headers, offset);
fout.seekp(0, ios::beg);
fout.write(headers, offset);
delete[] headers;
fout.seekp(offset, ios::beg);
for (int i = 0; i < filesize-offset; i++) {
if (i < 255) {
fout.put(i);
} else {
fout.put(h_buffer[i]);
}
}
fout.close();
// clean up
delete[] h_buffer;
}
}
