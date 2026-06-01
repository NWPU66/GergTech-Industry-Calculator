cmake -S . -B Build -G "Ninja"
cmake --build Build
powershell ./Build/GTIC.exe
