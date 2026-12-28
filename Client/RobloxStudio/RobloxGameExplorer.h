/* RobloxStudio/RobloxGameExplorer.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "reflection/Type.h"
#include "rbx/CEvent.h"
#include "Script/LuaSourceContainer.h"
#include "Util/ContentId.h"
//- #include "Util/HttpAsync.h"
#include "V8DataModel/ContentProvider.h"

#include <QIcon>
#include <QPointer>
#include <QString>
#include <QKeyEvent>
#include <QLineEdit>
#include <QTreeView>

#include <boost/function.hpp>
#include <boost/optional.hpp>
#include <boost/thread/mutex.hpp>
#include <boost/thread/future.hpp>

class QLabel;
class QPushButton;
class QStandardItem;
class QStandardItemModel;


enum EntityCategory
{
    ENTITY_CATEGORY_Places, // the node that places are inserted under
    ENTITY_CATEGORY_DeveloperProducts, // The node that dev products are inserted under
	ENTITY_CATEGORY_Badges,
	ENTITY_CATEGORY_NamedAssets,
    ENTITY_CATEGORY_MAX
};

enum AliasType
{
	ALIAS_TYPE_Asset = 1,
	ALIAS_TYPE_DeveloperProduct = 2,
	ALIAS_TYPE_AssetVersion = 3,
};

enum AssetTypeId
{
	ASSET_TYPE_ID_Image = 1,
	ASSET_TYPE_ID_Script = 5,
	ASSET_TYPE_ID_Animation = 24
};

// Caller is responsible for thread safety when using setter methods
class EntityProperties
{
public:
	EntityProperties();

	void setFromJsonFuture(const boost::shared_future<std::string>& jsonFuture);
	void setFromValueTable(const boost::shared_ptr<const RBX::Reflection::ValueTable>& valueTable);
	void setFromEntitySettings(EntityProperties& other);
	std::string asJson();
	void waitUntilLoaded();
	bool isLoadedAndParsed() const;
	template<class T>
	boost::optional<T> get(const std::string& fieldName)
	{
		boost::optional<RBX::Reflection::Variant> var = getVariant(fieldName);
		if (var.is_initialized() && var->isType<T>())
		{
			return var->cast<T>();
		}
		return boost::optional<T>();
	}
	boost::optional<RBX::Reflection::Variant> getVariant(const std::string& fieldName);
	// Caller is responsible for ensuring the thread safety of this call
	template<class T>
	void set(const std::string& fieldName, const T& value)
	{
		waitUntilLoaded();
		data[fieldName] = value;
	}

	typedef std::vector<EntityProperties> EntityCollection;
	void addChild(const EntityProperties& child) 
	{
		children.push_back(child);
	}
	EntityCollection& getChildren() 
	{
		return children;
	}

private:
	bool hasPendingFuture;
	boost::shared_future<std::string> jsonFuture;
	bool ableToGetFuture;
	bool ableToParseJson;
	RBX::Reflection::ValueTable data;
	EntityCollection children;
};

class UniverseSettings
{
public:
	void setFromJsonFuture(const boost::shared_future<std::string>& jsonFuture);
	void waitUntilLoaded();
	bool isLoadedAndParsed() const;
	bool hasRootPlace();
	int rootPlaceId();
	std::string getName();
	void setName(const std::string& newName);
	bool currentUserHasAccess();
	std::string asJson();

private:
	EntityProperties properties;
};

struct CategoryWebSettings
{
	std::string jsonItemGroupFieldName;
	std::string jsonItemIdFieldName;
	std::string perItemIdFieldName;
	std::string fetchPageUrlFormatString;
	std::string createFormatString;
	std::string updateFormatString;
	std::string removeFormatString;
	std::string getContentFormatString;
	std::string writeContentFormatString;
	boost::function<void(int, EntityProperties*)> propertiesFixer;
};

class EntityPropertiesForCategory;



































class AddImageDialog;
































class AbortableLineEdit;





























class RobloxGameExplorer;


















































































































































