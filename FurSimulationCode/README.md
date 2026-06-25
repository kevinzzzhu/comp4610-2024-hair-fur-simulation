# Hair Simulation Code

This code implements the FTL, PBD, IPBD, SBD (Reform), and XPBD algorithms for hair generation

## Environment Installation

Mainly need to install OpenGL, GLM, GLUT, Boost four parts, according to the problem information in vscode to install the corresponding environment.

Below is a reference of the installation commands under Ubuntu system, please install the missing libraries according to your system and vscode prompt.

### OpenGL

sudo apt install build-essential



sudo apt install mesa-utils
sudo apt install libgl1-mesa-dev



sudo apt install libglfw3 libglfw3-dev

sudo apt install libglew-dev



### GLM

sudo apt-get install libglm-dev

### GLUT

sudo apt install freeglut3 freeglut3-dev

### Boost

sudo apt install libboost-all-dev



## Run

After compiling, go to the build folder and run . /fur --[algorithm name abbreviation].
The specifics are optional:
. /fur --ftl
. /fur --pbd
. /fur --ipbd
. /fur --sbd
. /fur --xpbd

