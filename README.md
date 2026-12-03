# MyCel-Core

## Building the project

### Debug build
cmake -S . -B buildDebug/
cmake --build buildDebug/

### Release build
cmake -DCMAKE_BUILD_TYPE=Release -S . -B buildRelease/
cmake --build buildRelease/



