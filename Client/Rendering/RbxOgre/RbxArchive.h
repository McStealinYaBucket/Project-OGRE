// Ogre::RbxArchive: the resource archive over a content folder that also resolves content URLs through the
// ContentProvider (RTTI vftables 0x00bc4dd4 and 0x00bc4e10).
#pragma once

#include <OgreArchive.h>
#include <OgreArchiveFactory.h>

#include <string>

namespace RBX
{
	class ContentProvider;
}

namespace Ogre
{
	// SIZE 0x44
	class RbxArchive : public Archive
	{
	public:
		RbxArchive(const String& name, const String& archiveType, RBX::ContentProvider* provider)
			: Archive(name, archiveType)
			, contentProvider(provider)
		{
		}

		std::string makeFullPath(const std::string& filename);

		bool isCaseSensitive() const { return false; }
		void load() {}
		void unload() {}

		DataStreamPtr open(const String& filename, bool readOnly = true) const;
		StringVectorPtr list(bool recursive = true, bool dirs = false);
		FileInfoListPtr listFileInfo(bool recursive = true, bool dirs = false);
		StringVectorPtr find(const String& pattern, bool recursive = true, bool dirs = false);
		bool exists(const String& filename);
		time_t getModifiedTime(const String& filename);
		FileInfoListPtr findFileInfo(const String& pattern, bool recursive = true, bool dirs = false) const;

	private:
		void findFiles(const String& pattern, bool recursive, bool dirs, StringVector* simpleList,
			FileInfoList* detailList) const;
		void findBuiltinFiles(const String& pattern, bool recursive, bool dirs, StringVector* simpleList,
			FileInfoList* detailList) const;

		RBX::ContentProvider* contentProvider;		// 0x40
	};

	// SIZE 0x24
	class RbxArchiveFactory : public ArchiveFactory
	{
	public:
		explicit RbxArchiveFactory(RBX::ContentProvider* provider);
		~RbxArchiveFactory();

		static RbxArchiveFactory* singleton();
		static void destroySingleton();
		static std::string getArchiveTypeName(RBX::ContentProvider* provider);

		const String& getType() const { return type; }
		Archive* createInstance(const String& name);
		void destroyInstance(Archive* archive);

	private:
		RBX::ContentProvider* contentProvider;		// 0x04
		std::string type;							// 0x08
	};
}
