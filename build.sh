#!/bin/bash

# Update and install dependencies (user will need to enter password if not already installed)
echo "Checking dependencies..."
sudo apt update && sudo apt install -y libopencv-dev g++ cmake

# Create and enter build directory
mkdir -p build
cd build

# Build
echo "Building..."
cmake ..
make

# Run
if [ $? -eq 0 ]; then
    echo "Build successful! Starting Detector..."
    ./Detector ../test.png
else
    echo "Build failed. Check if libopencv-dev is installed correctly."
fi

cd ..
