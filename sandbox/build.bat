if exist build\ (
  RMDIR /S /Q build
)
if exist main.exe (
  DEL main.exe
)

MKDIR build
CD build
cmake -G "MinGW Makefiles" ..
mingw32-make -j 4
CD ..
COPY build\main.exe .
