<a name="readme-top"></a>

#

## Building and running with VS&nbsp;Code

1. **Install a C++ compiler with OpenMP support.** On Ubuntu run
   `sudo apt-get install build-essential libomp-19-dev`. For macOS use
   `brew install llvm libomp`. Windows users can build in WSL or with
   MinGW that includes OpenMP.
2. **Open the folder in Visual Studio Code** and ensure the C/C++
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
