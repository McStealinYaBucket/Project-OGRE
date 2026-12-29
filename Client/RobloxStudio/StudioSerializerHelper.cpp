/* RobloxStudio/StudioSerializerHelper.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/**
 * StudioSerializerHelper.cpp
 * Copyright (c) 2013 ROBLOX Corp. All Rights Reserved.
 */

#include "stdafx.h"
#include "decomp.h"
#include "StudioSerializerHelper.h"

// Qt Headers
#include <QFileInfo>
#include <QTemporaryFile>
#include <QDir>
#include <QCryptographicHash>

// Roblox Headers
#include "v8datamodel/DataModel.h"
//- #include "V8DataModel/PartOperationAsset.h"
#include "v8xml/XmlSerializer.h"
#include "v8xml/SerializerBinary.h"
#include "V8DataModel/DebuggerManager.h"
#include "util/MD5Hasher.h"

// Roblox Studio Headers
#include "UpdateUIManager.h"
#include "QtUtilities.h"
#include "StudioUtilities.h"
#include "RobloxMainWindow.h"

FASTFLAG(LuaDebugger)
FASTFLAG(StudioCSGAssets)

QMutex StudioSerializerHelper::m_Mutex;

static void reportSaveError(const QString& fileName, const QString& errorMessage)
{
	const QString message = QObject::tr("Error saving file '%1' - %2").arg(fileName).arg(errorMessage);
	RBX::StandardOut::singleton()->printf(RBX::MESSAGE_ERROR, qPrintable(message));
}

// The binary and synchronous paths finish before this returns; the asynchronous one hands the XML to a thread.
// STUB: STUDIO 0x00481d50
bool StudioSerializerHelper::saveAs(
    const QString&  fileName,
    const QString&  label,
    bool            asynchronous,
    bool            useBinaryFormat,
    RBX::DataModel* pDataModel,
    QString&        outErrorMessage)
{
	outErrorMessage.clear();

	if (fileName.isEmpty())
	{
		outErrorMessage = "Invalid filename for saving.";
		reportSaveError(fileName, outErrorMessage);
		return false;
	}

	QString outputFileName = fileName;
	if (!outputFileName.endsWith(".rbxl", Qt::CaseInsensitive) && !outputFileName.endsWith(".rbxlx", Qt::CaseInsensitive))
		outputFileName.append(".rbxl");

	QFileInfo fileInfo(outputFileName);
	if (fileInfo.exists() && !fileInfo.isWritable())
	{
		outErrorMessage = tr(
			"Failed to write to file '%1'.\n\n"
			"Make sure this file is not set to read-only.").arg(outputFileName);
		reportSaveError(fileName, outErrorMessage);
		return false;
	}

	bool result = false;
	if (useBinaryFormat)
	{
		UpdateUIManager::Instance().waitForLongProcess(
			label,
			boost::bind(&StudioSerializerHelper::serializeBinary, outputFileName, pDataModel, &result, &outErrorMessage));
	}
	else
	{
		XmlElement* xml = SerializerV2::newRootElement();

		if (!asynchronous)
			UpdateUIManager::Instance().setBusy(true);

		UpdateUIManager::Instance().waitForLongProcess(
			label,
			boost::bind(&StudioSerializerHelper::generateXML, pDataModel, xml));

		if (asynchronous)
		{
			// serializeXMLAsynchronous deletes the XML
			delete new boost::thread(boost::bind(&StudioSerializerHelper::serializeXMLAsynchronous, outputFileName, xml));
			result = true;
		}
		else
		{
			UpdateUIManager::Instance().waitForLongProcess(
				label,
				boost::bind(&StudioSerializerHelper::serializeXML, outputFileName, xml, &result, &outErrorMessage));
			UpdateUIManager::Instance().setBusy(false);
		}
	}

	if (FFlag::LuaDebugger && result)
		saveDebuggerData(StudioUtilities::getDebugInfoFile(fileName));

	if (!result)
		reportSaveError(fileName, outErrorMessage);

	return result;
}

/**
 * Given a datamodel, generate the XML required for saving.
 *  
 */
void StudioSerializerHelper::generateXML(
    RBX::DataModel* pDataModel,
    XmlElement*     xml )
{
    RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);
    pDataModel->writeChildren(xml,RBX::SerializationCreator);
}

/**
 * Serialize XML to disk.
 *  The xml elements will be deleted after serialization.
 */
void StudioSerializerHelper::serializeXML(
    const QString&  fileName,
    XmlElement*     xml,
    bool*           outResult,
    QString*        outErrorMessage )
{
    QMutexLocker locker(&m_Mutex);

    RBXASSERT(xml);
    RBXASSERT(outResult);
    RBXASSERT(outErrorMessage);

    *outResult = false;
    *outErrorMessage = "";

    // create a temp file on disk, open to force creation
    QTemporaryFile tempFile(QDir::tempPath() + "/RBX-XXXXXX.rbxl");
    if ( !tempFile.open() )
    {
        *outErrorMessage = tr(
            "Failed to open temporary file while saving.\n\n"
            "Make sure there is enough hard drive space for the directory '%1' "
            "and please try again.").
            arg(QDir::tempPath());
        *outResult = false;
        return;
    }

	try
	{
		std::ofstream stream;
	    stream.open(qPrintable(tempFile.fileName()),std::ios_base::out | std::ios::binary);
		
        // serialize the data model
		TextXmlWriter machine(stream);
        machine.serialize(xml);

		// don't need XML any more, delete it
        delete xml;

        // force the temp file to flush and be unlocked
        stream.close();
        tempFile.close();

        // remove original file
        QFileInfo outputFileInfo(fileName);
        if ( outputFileInfo.exists() && !QFile::remove(fileName) )
        {
            *outErrorMessage = tr(
                "Failed to delete original file '%1'.\n\n"
                "Original data has not been overwritten.  "
                "Please try again or save with a different file name." ).
                arg(fileName);
            *outResult = false;
            return;
        }

        // rename temp file to original file - cross fingers that this works!
        if ( !QFile::copy(tempFile.fileName(),fileName) )
        {
            *outErrorMessage = tr(
                "Failed to save data to '%1'.\n\n"
                "Data is temporarily saved in '%2'." ).
                arg(fileName).arg(tempFile.fileName());
            tempFile.setAutoRemove(false);  // don't remove it, this is a valid copy
            *outResult = false;
            return;
		}

		if (FFlag::LuaDebugger)
			StudioSerializerHelper::saveDebuggerData(StudioUtilities::getDebugInfoFile(fileName));

        *outResult = true;
	}	
	catch (...)
	{
        *outResult = false;
		*outErrorMessage = tr(
            "Error in saving data to '%1'.\n\n"
            "Please try again or save with a different file name." ).
            arg(fileName);
	}
}

void StudioSerializerHelper::serializeXMLAsynchronous(
    const QString&  fileName,
    XmlElement*     xml )
{
    QMutexLocker locker(&m_Mutex);
    RBXASSERT(xml);

    // create a temp file on disk, open to force creation
    QTemporaryFile tempFile(QDir::tempPath() + "/RBX-XXXXXX.rbxl");
    if ( !tempFile.open() )
    {
        QString message = tr(
            "Failed to open temporary file while saving.\n\n"
            "Make sure there is enough hard drive space for the directory '%1' "
            "and please try again.").
            arg(QDir::tempPath());
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,qPrintable(message));
        return;
    }

	try
	{
		std::ofstream stream;
	    stream.open(qPrintable(tempFile.fileName()),std::ios_base::out | std::ios::binary);
		
        // serialize the data model
		TextXmlWriter machine(stream);
        machine.serialize(xml);

		// don't need XML any more, delete it
        delete xml;

        // force the temp file to flush and be unlocked
        stream.close();
        tempFile.close();

        // remove original file
        QFileInfo outputFileInfo(fileName);
        if ( outputFileInfo.exists() && !QFile::remove(fileName) )
        {
            QString message = tr(
                "Failed to delete original file '%1'.\n\n"
                "Original data has not been overwritten.  "
                "Please try again or save with a different file name." ).
                arg(fileName);
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,qPrintable(message));
            return;
        }

        // rename temp file to original file - cross fingers that this works!
        if ( !QFile::copy(tempFile.fileName(),fileName) )
        {
            QString message = tr(
                "Failed to save data to '%1'.\n\n"
                "Data is temporarily saved in '%2'." ).
                arg(fileName).arg(tempFile.fileName());
            tempFile.setAutoRemove(false);  // don't remove it, this is a valid copy
            RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,qPrintable(message));
            return;
		}

		if (FFlag::LuaDebugger)
			StudioSerializerHelper::saveDebuggerData(StudioUtilities::getDebugInfoFile(fileName));
	}	
	catch (...)
	{
        QString message = tr(
            "Error in saving data to '%1'.\n\n"
            "Please try again or save with a different file name." ).
            arg(fileName);
        RBX::StandardOut::singleton()->print(RBX::MESSAGE_ERROR,qPrintable(message));
	}
}

void StudioSerializerHelper::serializeBinary(
    const QString&  fileName,
    RBX::DataModel* pDataModel,
    bool*           outResult,
    QString*        outErrorMessage )
{
    QMutexLocker locker(&m_Mutex);
    RBXASSERT(pDataModel);

    *outResult = false;
    *outErrorMessage = "";

    // create a temp file on disk, open to force creation
    QTemporaryFile tempFile(QDir::tempPath() + "/RBX-XXXXXX.bin.rbxl");
    if ( !tempFile.open() )
    {
        *outErrorMessage = tr(
            "Failed to open temporary file while saving.\n\n"
            "Make sure there is enough hard drive space for the directory '%1' "
            "and please try again.").
            arg(QDir::tempPath());
        *outResult = false;
        return;
    }

	try
	{
		std::ofstream stream;
	    stream.open(qPrintable(tempFile.fileName()),std::ios_base::out | std::ios::binary);
		
        // serialize the data model
		RBX::SerializerBinary::serialize(stream,pDataModel);

        // force the temp file to flush and be unlocked
        stream.close();
        tempFile.close();

        // remove original file
        QFileInfo outputFileInfo(fileName);
        if ( outputFileInfo.exists() && !QFile::remove(fileName) )
        {
            *outErrorMessage = tr(
                "Failed to delete original file '%1'.\n\n"
                "Original data has not been overwritten.  "
                "Please try again or save with a different file name." ).
                arg(fileName);
            *outResult = false;
            return;
        }

        // rename temp file to original file - cross fingers that this works!
        if ( !QFile::copy(tempFile.fileName(),fileName) )
        {
             *outErrorMessage = tr(
                "Failed to save data to '%1'.\n\n"
                "Data is temporarily saved in '%2'." ).
                arg(fileName).arg(tempFile.fileName());
            tempFile.setAutoRemove(false);  // don't remove it, this is a valid copy
            *outResult = false;
            return;
		}

		if (FFlag::LuaDebugger)
			StudioSerializerHelper::saveDebuggerData(StudioUtilities::getDebugInfoFile(fileName));

        *outResult = true;
	}	
	catch (...)
	{
        *outResult = false;
		*outErrorMessage = tr(
            "Error in saving data to '%1'.\n\n"
            "Please try again or save with a different file name." ).
            arg(fileName);
	}
}

QByteArray StudioSerializerHelper::getDataModelHash(RBX::DataModel* pDataModel)
{
	std::stringstream strStream(std::ios_base::out | std::ios::binary);
	{
		RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Read);
		RBX::SerializerBinary::serialize(strStream, pDataModel);
	}
	QByteArray byteArray = QByteArray(strStream.str().c_str(), strStream.str().length());

	QCryptographicHash shaHasher(QCryptographicHash::Sha1);
	shaHasher.addData(byteArray);
	QByteArray dataModelHash = shaHasher.result();
	return dataModelHash;
}

bool StudioSerializerHelper::saveAsIfModified(const QByteArray& hashToCompareWith, RBX::DataModel* pDataModel, const QString& fileName)
{
	bool result = false;

	std::stringstream strStream(std::ios_base::out | std::ios::binary);
	{
		RBX::DataModel::LegacyLock lock(pDataModel, RBX::DataModelJob::Write);
		RBX::SerializerBinary::serialize(strStream, pDataModel);
	}

	QByteArray byteArray = QByteArray(strStream.str().c_str(), strStream.str().length());
	QCryptographicHash shaHasher(QCryptographicHash::Sha1);
	shaHasher.addData(byteArray);

	QByteArray dataModelHash = shaHasher.result();
	if (dataModelHash != hashToCompareWith)
	{
		try 
		{
			std::ofstream stream;
			stream.open(qPrintable(fileName),std::ios_base::out | std::ios::binary);
			stream.write( strStream.str().c_str(), strStream.str().length() );
			stream.close();
			result = true;
		}

		catch (...)
		{
		}
	}

	return result;
}

bool StudioSerializerHelper::saveDebuggerData(const QString& debugInfoFile)
{
	STUB(0x7d00009a);
	return bool();
}
