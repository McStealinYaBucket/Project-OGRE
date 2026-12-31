// Ogre::RbxArchive (STUDIO 0x0058ee40..0x005913c0). The folder walk is Ogre 1.8's FileSystemArchive in its wide
// character form, with a fixed list of files used for folders other than the shader and platform content ones.
#include "RbxArchive.h"

#include "Util/ContentId.h"
#include "V8DataModel/ContentProvider.h"

#include <OgreDataStream.h>
#include <OgreException.h>
#include <OgreUTFString.h>

#include <cctype>
#include <fstream>
#include <io.h>
#include <shlwapi.h>
#include <sstream>
#include <sys/stat.h>

#pragma comment(lib, "shlwapi.lib")

namespace RBX
{
	std::string utf8_encode(const std::wstring& path);
	std::wstring utf8_decode(const std::string& path);
}

namespace Ogre
{
	static RbxArchiveFactory* s_instance;		// 0x00f592bc
	static bool s_unk0x00ec17e5 = true;			// lists the fixed files for other folders

	struct BuiltinFile
	{
		const char* directory;
		const char* name;
	};

	static const BuiltinFile s_builtinFiles[] =	// 0x00e847f8
	{
		{"fonts/", "Arial-18pt.dds"},
		{"fonts/", "Arial-18pt.fontdef"},
		{"fonts/", "Arial-48pt.dds"},
		{"fonts/", "Arial-48pt.fontdef"},
		{"fonts/", "ArialBold-18pt.dds"},
		{"fonts/", "ArialBold-18pt.fontdef"},
		{"fonts/", "ArialBold-48pt.dds"},
		{"fonts/", "ArialBold-48pt.fontdef"},
		{"fonts/", "Legacy-18pt.dds"},
		{"fonts/", "Legacy-18pt.fontdef"},
		{"fonts/", "Legacy-64pt.dds"},
		{"fonts/", "Legacy-64pt.fontdef"},
		{"particles/", "explosion.particle"},
		{"particles/", "fire.particle"},
		{"particles/", "forceFieldBeam.particle"},
		{"particles/", "forceFieldRadial.particle"},
		{"particles/", "smoke.particle"},
		{"particles/", "sparkles.particle"},
		{"textures/", "Smoke.png"},
		{"textures/", "explosion.png"},
		{"textures/", "face.png"},
		{"textures/", "fire_0.png"},
		{"textures/", "glow.png"},
		{"textures/", "spark.png"},
		{"textures/", "sparkle.png"},
		{"textures/", "ConcreteFallback.dds"},
		{"textures/", "Crinkled_Normal.dds"},
		{"textures/", "DPlate_Normal.dds"},
		{"textures/", "Grass_Texture.jpg"},
		{"textures/", "HorizLines_normal.dds"},
		{"textures/", "RustGradient.png"},
		{"textures/", "Sand_Normal.dds"},
		{"textures/", "SlateTile.dds"},
		{"textures/", "SurfacesDefault.png"},
		{"textures/", "dirt.jpg"},
		{"textures/", "noiseL8_32x32x32.dds"},
		{"textures/", "penv.dds"},
		{"textures/", "vol_ice_cracked2.dds"},
		{"textures/", "water_Subsurface.dds"},
		{"textures/", "water_Wave.dds"},
	};

	// FUNCTION: STUDIO 0x0058ece0
	static bool isAbsolutePath(const char* path)
	{
		if (isalpha(static_cast<unsigned char>(path[0])) && path[1] == ':')
			return true;
		return path[0] == '/' || path[0] == '\\';
	}

	// FUNCTION: STUDIO 0x0058ed10
	static std::string concatenatePath(const std::string& base, const std::string& name)
	{
		if (base.empty() || isAbsolutePath(name.c_str()))
			return name;
		else
			return base + '/' + name;
	}

	// FUNCTION: STUDIO 0x0058ee40
	std::string RbxArchive::makeFullPath(const std::string& filename)
	{
		std::string result;
		RBX::ContentId id(filename);
		if (id.isAsset())
		{
			result = RBX::ContentProvider::findAsset(id);
		}
		else if (id.isHttp())
		{
			if (!contentProvider)
				return "";

			result = contentProvider->getFile(RBX::ContentId::fromUrl(filename));
			if (!isAbsolutePath(result.c_str()))
				result = concatenatePath(mName, result);
		}
		else if (!isAbsolutePath(filename.c_str()))
		{
			result = concatenatePath(mName, filename);
		}
		else
		{
			result = filename;
		}
		return result;
	}

	static int statPath(const std::string& path, struct _stat64i32* tagStat)
	{
		return _wstat64i32(RBX::utf8_decode(path).c_str(), tagStat);
	}

	// FUNCTION: STUDIO 0x0058f050
	bool RbxArchive::exists(const String& filename)
	{
		struct _stat64i32 tagStat;
		return statPath(makeFullPath(filename), &tagStat) == 0;
	}

	// FUNCTION: STUDIO 0x0058f0f0
	time_t RbxArchive::getModifiedTime(const String& filename)
	{
		struct _stat64i32 tagStat;
		bool ret = statPath(makeFullPath(filename), &tagStat) == 0;
		if (ret)
			return tagStat.st_mtime;
		else
			return 0;
	}

	// FUNCTION: STUDIO 0x0058f1c0
	RbxArchiveFactory::~RbxArchiveFactory()
	{
		if (!contentProvider)
			s_instance = 0;
	}

	// FUNCTION: STUDIO 0x0058f220
	void RbxArchiveFactory::destroyInstance(Archive* archive)
	{
		delete archive;
	}

	// FUNCTION: STUDIO 0x0058f240
	void RbxArchiveFactory::destroySingleton()
	{
		delete s_instance;
	}

	// STUB: STUDIO 0x0058f4f0
	DataStreamPtr RbxArchive::open(const String& filename, bool readOnly) const
	{
		std::string fullPath;
		if (RBX::ContentProvider::isUrl(filename))
		{
			fullPath = contentProvider->getFile(RBX::ContentId::fromUrl(filename));
			if (!isAbsolutePath(fullPath.c_str()))
				fullPath = concatenatePath(mName, fullPath);
		}
		else
		{
			fullPath = concatenatePath(mName, filename);
		}

		struct _stat64i32 tagStat;
		_wstat64i32(RBX::utf8_decode(fullPath).c_str(), &tagStat);

		std::ifstream* origStream = OGRE_NEW_T(std::ifstream, MEMCATEGORY_GENERAL)();
		origStream->open(RBX::utf8_decode(fullPath).c_str(), std::ios::in | std::ios::binary);

		if (origStream->fail())
		{
			OGRE_DELETE_T(origStream, basic_ifstream, MEMCATEGORY_GENERAL);
			OGRE_EXCEPT(Exception::ERR_FILE_NOT_FOUND, "Cannot open file: " + filename, "RbxArchive::open");
		}

		FileStreamDataStream* stream = OGRE_NEW FileStreamDataStream(filename, origStream, tagStat.st_size, true);
		return DataStreamPtr(stream);
	}

	// FUNCTION: STUDIO 0x0058f7f0
	std::string RbxArchiveFactory::getArchiveTypeName(RBX::ContentProvider* provider)
	{
		std::ostringstream stream;
		stream << "RbxArchive" << std::hex << reinterpret_cast<int>(provider);
		return stream.str();
	}

	// FUNCTION: STUDIO 0x0058fab0
	Archive* RbxArchiveFactory::createInstance(const String& name)
	{
		return OGRE_NEW RbxArchive(name, getArchiveTypeName(contentProvider), contentProvider);
	}

	// FUNCTION: STUDIO 0x0058fb60
	RbxArchiveFactory::RbxArchiveFactory(RBX::ContentProvider* provider)
		: contentProvider(provider)
	{
		type = getArchiveTypeName(contentProvider);
	}

	// FUNCTION: STUDIO 0x0058fbf0
	RbxArchiveFactory* RbxArchiveFactory::singleton()
	{
		if (!s_instance)
			s_instance = OGRE_NEW RbxArchiveFactory(0);
		return s_instance;
	}

	// STUB: STUDIO 0x005906f0
	void RbxArchive::findBuiltinFiles(const String& pattern, bool recursive, bool dirs, StringVector* simpleList,
		FileInfoList* detailList) const
	{
		for (int i = 0; i < sizeof(s_builtinFiles) / sizeof(s_builtinFiles[0]); ++i)
		{
			const BuiltinFile file = s_builtinFiles[i];
			if (!PathMatchSpecA(file.name, pattern.c_str()))
				continue;

			if (simpleList)
			{
				simpleList->push_back(std::string(file.directory) + file.name);
			}
			else if (detailList)
			{
				FileInfo fileInfo;
				fileInfo.archive = this;
				fileInfo.filename = std::string(file.directory) + file.name;
				fileInfo.basename = file.name;
				fileInfo.path = file.directory;
				fileInfo.compressedSize = 1;
				fileInfo.uncompressedSize = 1;
				detailList->push_back(fileInfo);
			}
		}
	}

	static bool isReservedDir(const char* name)
	{
		return name[0] == '.' && (name[1] == 0 || (name[1] == '.' && name[2] == 0));
	}

	static bool contains(const String& text, const char* what)
	{
		return text.rfind(what) != String::npos;
	}

	// STUB: STUDIO 0x005908d0
	void RbxArchive::findFiles(const String& pattern, bool recursive, bool dirs, StringVector* simpleList,
		FileInfoList* detailList) const
	{
		if (s_unk0x00ec17e5 && !contains(mName, "shaders") && !contains(mName, "platformcontent"))
		{
			findBuiltinFiles(pattern, recursive, dirs, simpleList, detailList);
			return;
		}

		intptr_t lHandle, res;
		struct _wfinddata64i32_t tagData;

		// pattern can contain a directory name, separate it from mask
		size_t pos1 = pattern.rfind('/');
		size_t pos2 = pattern.rfind('\\');
		if (pos1 == pattern.npos || ((pos2 != pattern.npos) && (pos1 < pos2)))
			pos1 = pos2;
		String directory;
		if (pos1 != pattern.npos)
			directory = pattern.substr(0, pos1 + 1);

		String full_pattern = concatenatePath(mName, pattern);

		lHandle = _wfindfirst64i32(RBX::utf8_decode(full_pattern).c_str(), &tagData);
		res = 0;
		while (lHandle != -1 && res != -1)
		{
			if ((dirs == ((tagData.attrib & _A_SUBDIR) != 0))
				&& (!dirs || !isReservedDir(RBX::utf8_encode(tagData.name).c_str())))
			{
				if (simpleList)
				{
					simpleList->push_back((UTFString(directory) + UTFString(tagData.name)).asUTF8());
				}
				else if (detailList)
				{
					FileInfo fileInfo;
					fileInfo.archive = this;
					fileInfo.filename = (UTFString(directory) + UTFString(tagData.name)).asUTF8();
					fileInfo.basename = RBX::utf8_encode(tagData.name);
					fileInfo.path = directory;
					fileInfo.compressedSize = tagData.size;
					fileInfo.uncompressedSize = tagData.size;
					detailList->push_back(fileInfo);
				}
			}
			res = _wfindnext64i32(lHandle, &tagData);
		}
		// Close if we found any files
		if (lHandle != -1)
			_findclose(lHandle);

		// Now find directories
		if (recursive)
		{
			String base_dir = mName;
			if (!directory.empty())
			{
				base_dir = concatenatePath(mName, directory);
				// Remove the last '/'
				base_dir.erase(base_dir.length() - 1, String::npos);
			}
			base_dir.append("/*");

			// Remove directory names from pattern
			String mask("/");
			if (pos1 != pattern.npos)
				mask.append(pattern.substr(pos1 + 1));
			else
				mask.append(pattern);

			lHandle = _wfindfirst64i32(RBX::utf8_decode(base_dir).c_str(), &tagData);
			res = 0;
			while (lHandle != -1 && res != -1)
			{
				std::string name = RBX::utf8_encode(tagData.name);
				if ((tagData.attrib & _A_SUBDIR) && !isReservedDir(name.c_str()))
				{
					// recurse
					String subdir = directory;
					subdir.append(name).append(mask);
					findFiles(subdir, recursive, dirs, simpleList, detailList);
				}
				res = _wfindnext64i32(lHandle, &tagData);
			}
			// Close if we found any files
			if (lHandle != -1)
				_findclose(lHandle);
		}
	}

	// FUNCTION: STUDIO 0x00591110
	StringVectorPtr RbxArchive::list(bool recursive, bool dirs)
	{
		StringVectorPtr ret(OGRE_NEW_T(StringVector, MEMCATEGORY_GENERAL)(), SPFM_DELETE_T);

		findFiles("*", recursive, dirs, ret.getPointer(), 0);

		return ret;
	}

	// FUNCTION: STUDIO 0x00591200
	FileInfoListPtr RbxArchive::listFileInfo(bool recursive, bool dirs)
	{
		FileInfoListPtr ret(OGRE_NEW_T(FileInfoList, MEMCATEGORY_GENERAL)(), SPFM_DELETE_T);

		findFiles("*", recursive, dirs, 0, ret.getPointer());

		return ret;
	}

	// FUNCTION: STUDIO 0x005912f0
	StringVectorPtr RbxArchive::find(const String& pattern, bool recursive, bool dirs)
	{
		StringVectorPtr ret(OGRE_NEW_T(StringVector, MEMCATEGORY_GENERAL)(), SPFM_DELETE_T);

		findFiles(pattern, recursive, dirs, ret.getPointer(), 0);

		return ret;
	}

	// FUNCTION: STUDIO 0x005913c0
	FileInfoListPtr RbxArchive::findFileInfo(const String& pattern, bool recursive, bool dirs) const
	{
		FileInfoListPtr ret(OGRE_NEW_T(FileInfoList, MEMCATEGORY_GENERAL)(), SPFM_DELETE_T);

		findFiles(pattern, recursive, dirs, 0, ret.getPointer());

		return ret;
	}
}
