<a name="readme-top"></a>

#






## Building and running with VS&nbsp;Code
**Open the folder in Visual Studio Code** and ensure the C/C++
   extension is installed. Use the integrated terminal or a `tasks.json`
   entry to compile with:

   ```bash
   g++ -O2 -fopenmp space.cpp -o space
   ```
3. **Place `space.bmp` in the same directory** as `space.cpp` and the
   executable. The program looks for that exact filename at runtime.
4. **Run the program** with:

   ```bash
   ./space
   ```

the space.bmp file is too big to upload to github.

### Output

kb24850@morpheus:~$ cd cs6850-sum25

kb24850@morpheus:~/cs6850-sum25$ g++ -O2 -fopenmp space.cpp -o space

kb24850@morpheus:~/cs6850-sum25$ OMP_NUM_THREADS=1 ./space

header: BM

filesize: 100001162

dummy 0

offset: 1162

The width: 10000

The height: 10000

The number of bits per pixel: 8

This bitmap appears to be a grayscale image with 8 bits per pixel

The first pixel is located in the bottom left. Its grayscale value is (0)

The second pixel is to the right. Its grayscale value is (0)

Timestep 1 / 10

Timestep 2 / 10

Timestep 3 / 10

Timestep 4 / 10

Timestep 5 / 10

Timestep 6 / 10

Timestep 7 / 10

Timestep 8 / 10

Timestep 9 / 10

Timestep 10 / 10

Time - 4614 ms

kb24850@morpheus:~/cs6850-sum25$ OMP_NUM_THREADS=4 ./space

header: BM

filesize: 100001162

dummy 0

offset: 1162

The width: 10000

The height: 10000

The number of bits per pixel: 8

This bitmap appears to be a grayscale image with 8 bits per pixel

The first pixel is located in the bottom left. Its grayscale value is (0)

The second pixel is to the right. Its grayscale value is (0)

Timestep 1 / 10

Timestep 2 / 10

Timestep 3 / 10

Timestep 4 / 10

Timestep 5 / 10

Timestep 6 / 10

Timestep 7 / 10

Timestep 8 / 10

Timestep 9 / 10

Timestep 10 / 10

Time - 1565.21 ms

kb24850@morpheus:~/cs6850-sum25$ ./space

header: BM

filesize: 100001162

dummy 0

offset: 1162

The width: 10000

The height: 10000

The number of bits per pixel: 8

This bitmap appears to be a grayscale image with 8 bits per pixel

The first pixel is located in the bottom left. Its grayscale value is (0)

The second pixel is to the right. Its grayscale value is (0)

Timestep 1 / 10

Timestep 2 / 10

Timestep 3 / 10

Timestep 4 / 10

Timestep 5 / 10

Timestep 6 / 10

Timestep 7 / 10

Timestep 8 / 10

Timestep 9 / 10

Timestep 10 / 10

Time - 430.56 ms

kb24850@morpheus:~/cs6850-sum25$ 

the output.bmp file is too big to upload to github.

my output.bmp says it's 10000 x 10000 and 95.4 MB.

this is the end of the output.



Portable Parallel N-Body With Barnes-Hut.

Overall goal: To implement a portable problem, specifically a particle gravitational attraction simulation.
General idea:
The Barnes-Hut algorithm helps improve an n-body simulation from a O(n2) problem to O(n log n).
Implement the algorithm in 2D space. Compute simulating N=100000 bodies using serial and OpenMP. Then submit
code and a report.
Background:
Gravitational attraction between two bodies is given by:
𝐹 = 𝐺 × 𝑚1𝑚2
𝑑2
Where G is the gravitational constant of 6.674×10−11 m3⋅kg−1⋅s−2, m1 and m2 are the two body masses in kilograms
respectively, and d is the distance between the two bodies, in meters. Determining the acceleration for m1 from m2
uses F = 𝑚𝑎. Thus,
𝑚1𝑎 = 𝐺 × 𝑚1𝑚2
𝑑2
Or
𝑎 = 𝐺 × 𝑚2
𝑑2
These can also be computed into an x component and a y component.
Once a body has acceleration values computed (in the x and y directions), determining velocity and position are
straightforward. Velocity is determined by
𝑣𝑛𝑒𝑤 = 𝑣𝑜𝑙𝑑 + 𝑎𝑡
Where 𝑎 is acceleration, 𝑡 is time, and 𝑣𝑜𝑙𝑑 is the velocity in the prior timestep.
Then position is determined by
𝑝𝑛𝑒𝑤 = 𝑝𝑜𝑙𝑑 + 𝑣𝑡
Where 𝑣 is velocity, 𝑡 is time, and 𝑝𝑜𝑙𝑑 is the position in the prior timestep.
The Main Problem:
Suppose N = 100,000 bodies. Determining one body’s movement after one time step requires interactions from the
other 99,999 bodies. Each remaining body must go through the same process. This is O(n^2). That’s too much for
large N.
An Approximation and Implementation:
A more efficient approach uses the Barnes-Hut algorithm. This algorithm uses a quad tree to approximate these
accelerations from all other bodies. A full description is given in the excellent writeup in the Appendix section. This
section describes the assignment’s implementation.
To start, each body is storied in a bodies array (or vector) of type struct Body. For example, suppose N = 3. bodies[0]
contains body ‘a’, with its positions, velocities, and accelerations. bodies[1] contains information for body ‘b’, and
bodies[2] contains information for ‘c’. Bodies themselves are not stored in the quadt ree. But quad tree nodes have
indexes that can refer to the bodies array if that node contains a body.
Each node in a tree can be found in a quad tree array (or vector). This may be a bit confusing to students who haven’t
seen trees built this way. Trees do not need to be only objects and pointers. A tree can often be more efficient using
only a compact array, and some indexing scheme which indicates where a node’s children can be found.
The quad tree is built so that each node can have up to four children, with each child node representing a quadrant. If
two bodies are found in the same quadrant, then that quadrant gets split into 4 smaller quadrants, which also
represents that child node now becoming a parent of four new children. This process continues until no two bodies
share a node.
At this point, the tree has external nodes and internal nodes. External nodes are those for a single body. Internal
nodes don’t hold a single body but instead hold the combined data of multiple child nodes (total mass and center of
mass). This assignment’s implementation allows all nodes, external or internal, to contain the same information. Each
node contains 1) where in the tree array its four children can be found (-1 if it is an external node and thus doesn’t
have children), 2) where in the body array this body’s information can be found (-1 if it’s an internal node), 3) the total
mass found in this region, and 4) the center of mass in the x and y coordinates of all bodies in this region. Suppose a
simple case of N = 3 with the following layout and quad tree:
This tree can be stored in an array of 5 elements. Let us call that array quadTree. (In the starter code, quadTree will
be pre-sized with more than enough room.) quadTree[0] starts as the root node only. Initially the root node doesn’t
even have children as the quadtree is being built, so its child node index is -1. quadTree[0] will also store a total mass
and center of masses (x and y) computed for all bodies. When the algorithm determines that this node needs to be an
internal node with more children, then quadTree[0].childIndex = 1, as that’s the first open index in quadtree to store
the first of 4 potential children. Also, quadTree[1].childIndex = -1, quadTree[2].childIndex = -1, quadTree[3].childIndex
= -1, and quadTree[4].childIndex = -1, as each child is initialized to have no children of their own. Then the algorithm
places ‘a’ in the first quadrant, so quadTree[1].bodyIndex would hold 0, because body[0] contains info about ‘a’. Also,a b ca
b
c
quadTree[1].totalMass gets a’s mass, as well as quadTree[1]’s center of mass also updated. quadTree[2] has no
body, so it is left alone. quadTree[3] holds a body ‘b’. So quadTree[1].totalMass gets b’s mass, as well as
quadTree[1]’s center of mass also updated. quadTree[4] is updated with info about ‘c’.
Suppose a fourth body joined in c’s region. Then quadTree[4] would become an internal node, and
quadTree[4].childIndex = 5, to indicate that its four child nodes can be found at quadTree[5] through quadtree[8].
Assignment process:
For this assignment, follow the TODO steps as outlined. Implement these steps:
• Create a quad tree using an array-based approach as previously described.
• Implement the Barnes-Hut algorithm in an OpenMP parallel loop. Compute each body’s updated acceleration
values.
• After the parallel loop, update the velocities and positions for each body. Particles that move outside the
starting region can be removed from the simulation. Now that the bodies have moved, the prior quad tree is
likely no longer valid, as some particles have moved into a new region.
• Repeat the prior three bullet points sufficient timesteps.
For now, proceed assuming each mass is 1 and each timestep is 10,000 seconds (t = 10000). Run the simulation for
sufficient timesteps, generate an output.bmp, and take a screenshot verifying that it has the correct expected shape.
Submit a brief report of your times as well as speedup of serial vs OpenMP execution. Serial execution can be forced
by simply setting the number of OpenMP threads to 1. Specify number of timesteps. Also submit a screenshot
verifying the overall image shape.
Sample code:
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


--------------------------------------------------------------------------------------------------------------------------
== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

<p align="right"><a href="#readme-top">back to top</a></p>
