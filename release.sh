cmake -S "$(sed -n 's/^CMAKE_HOME_DIRECTORY:INTERNAL=//p' CMakeCache.txt)" -B . -DCMAKE_BUILD_TYPE=RelWithDebInfo
