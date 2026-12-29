#!/bin/sh
# Ogre 1.8's headers (MIT) for Client/Rendering/RbxOgre, into 3rdparty/_downloads/ogre-1.8.1, with the build settings the 2013
# OgreMain.dll was built with: no threads, NED pooling, STL containers on Ogre's allocator. The clients shipped 1.8.0; 1.8.1's
# headers give the same vtables and member offsets for every class used here. Then run CMake again.
set -e
cd "$(dirname "$0")/.."
D=3rdparty/_downloads/ogre-1.8.1
mkdir -p "$D"
curl -fL https://github.com/OGRECave/ogre/archive/refs/tags/v1-8-1.tar.gz |
    tar xz -C "$D" --strip-components=2 ogre-1-8-1/OgreMain/include
cat > "$D/include/OgreBuildSettings.h" <<'H'
#ifndef __Custom_Config_H_
#define __Custom_Config_H_
#define OGRE_CONFIG_LITTLE_ENDIAN
#define OGRE_DOUBLE_PRECISION 0
#define OGRE_MEMORY_ALLOCATOR 4
#define OGRE_CONTAINERS_USE_CUSTOM_MEMORY_ALLOCATOR 1
#define OGRE_STRING_USE_CUSTOM_MEMORY_ALLOCATOR 0
#define OGRE_MEMORY_TRACKER_DEBUG_MODE 0
#define OGRE_MEMORY_TRACKER_RELEASE_MODE 0
#define OGRE_THREAD_SUPPORT 0
#define OGRE_THREAD_PROVIDER 0
#define OGRE_NO_FREEIMAGE 1
#define OGRE_NO_DDS_CODEC 0
#define OGRE_NO_PVRTC_CODEC 1
#define OGRE_NO_ZIP_ARCHIVE 1
#define OGRE_NO_VIEWPORT_ORIENTATIONMODE 1
#define OGRE_NO_GLES2_CG_SUPPORT 1
#define OGRE_NO_GLES2_GLSL_OPTIMISER 1
#define OGRE_USE_NEW_COMPILERS 1
#define OGRE_USE_BOOST 0
#define OGRE_PROFILING 0
#endif
H
echo "Ogre headers in $D/include"
