# Karatsuba multiplication algorithm

This repository contains the 2026-2027 Algorithms Heritage project.  
It contains:

- [README (this file)](README.md)
- [REPORT](REPORT.md)
- Install script
- [Original paper (Download it to see it)](KaratsubaOfman.pdf)

## How to compile

There are two ways to compile the code: using the script and manual.

### Install script (method 1)

Clone this repository on your machine with the following command:
`git clone https://github.com/notModo/ADS27_Group05_mult_karatsuba.git`.
After that "cd" into it and make sure to give permissions to the script with
`chmod +x install.sh`. After that you can start it with `./install.sh` and watch
the magic happen. After compiling a message will tell you to run the program
with `./build/karatsuba`. The executable will always be located inside the
`build/` folder.

### Manual installation (method 2)

If you prefer to compile it manually you can do so as follows.  
Clone this repository on your machine with the following command:
`git clone https://github.com/notModo/ADS27_Group05_mult_karatsuba.git`.
After that "cd" into it and create the build folder and cd to it
immediately with `mkdir build && cd build/`.  
Then, with `CMake ..` you'll make the build files and finally create the executable
with `make`. The `karatsuba` executable will be built inside of the build folder.  
Run it from there with `./karatsuba` or go back to the root folder and run it
from there with the full path.

#### Important notes on usage

Note that depending on the way you run the executable, you might find the
`benchmarks.txt` in different positions. Long story short, if you run it inside
the build folder, it will output there. On the other hand if you run it from
the root folder(or any other like the home directory) it will be written there.  
Our advice is to run it from the root folder of the project with `./build/karatsuba`.  

##### Authors of this project  

- Faruq Alani  
- Luca Modonutti  
- Domitila Oceda
