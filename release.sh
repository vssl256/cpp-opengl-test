cmake -S "$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' build/CMakeCache.txt)" -B build/ -DCMAKE_BUILD_TYPE=RelWithDebInfo
