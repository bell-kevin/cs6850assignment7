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
