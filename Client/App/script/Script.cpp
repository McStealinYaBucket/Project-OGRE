#include "Util/AsyncHttpQueue.h"
#include "Network/ChatFilter.h"
#include "V8DataModel/Humanoid.h"
#include "V8DataModel/TeleportService.h"
/* App/v8datamodel/Script.cpp -- October 2013 (full C1 port).
   Recon evidence: see V8DataModel/Script.h header comment (batches 730-771, MAC dbq24).
   Verbatim sources: Script ctor 0x1812DC (batch768 disasm), requestCode 0x182D00
   (batch742:216-257), preloadCode 0x18290E (batch768:141-160), requestHash 0x182DE2
   (batch768:170-179), isRobloxScript 0x182DA4 (batch742:280-294), setEmbeddedCode
   0x180F08 (batch747:468-504), getEmbeddedCodeSafe 0x180E52 (batch747:507-535),
   getHashSlow 0x182F18 (batch745:397+), initStatics sub_1814B5 (batch763:218-249,
   literal "print 'Hello world!'\r\n"), ES setCode 0x181790 (batch742:344 /
   batch770:297-320), ES CalculateHash (batch770:329-342), ES embeddedCodeIsReady
   0x1821EC (batch745:411 / batch770:347-422), ES requestEmbeddedCode 0x182446
   (batch770:426-499). */

#include "stdafx.h"

#include "V8DataModel/Script.h"
#include "V8DataModel/ScriptInformationProvider.h"
#include "V8DataModel/DataModelJob.h"
#include "V8DataModel/DataModel.h"	// requestEmbeddedCode's submitTask re-question arm

#include "V8Tree/Service.h"
#include "Network/Players.h"
#include "Util/MD5Hasher.h"
#include "Util/DFFlag.h"

#include <boost/bind.hpp>

namespace RBX {
	const char* const sScript = "Script";
}

using namespace RBX;

namespace {

	boost::once_flag s_staticsOnce = BOOST_ONCE_INIT;
	boost::flyweight<ProtectedString> s_emptyScriptCode;	// STUDIO 0x00f86564
	boost::flyweight<ProtectedString> s_defaultScriptCode;	// STUDIO 0x00f86608

	// STUB: PLAYER 0x0066e870
	// STUB: STUDIO 0x0077f5d0
	void initStatics()
	{
		s_defaultScriptCode = ProtectedString::fromTrustedSource("print 'Hello world!'\r\n");
		s_emptyScriptCode = ProtectedString();
		RBXASSERT(s_emptyScriptCode == ProtectedString::emptyString);
	}

	// Marks the player when a script's code no longer has the hash it was checked with.
	void reportChangedCode(boost::weak_ptr<DataModel> weakDataModel)
	{
		if (boost::shared_ptr<DataModel> dataModel = weakDataModel.lock())
			if (Network::Player* player = Network::Players::findLocalPlayer(dataModel.get()))
				player->reportStat("rocky");
	}

} // anonymous namespace

REFLECTION_BEGIN();
const Reflection::PropDescriptor<Script, ProtectedString> Script::prop_EmbeddedSourceCode("Source", category_Data, &Script::getEmbeddedCodeSafe, &Script::setEmbeddedCode, Reflection::PropertyDescriptor::STANDARD, Security::LocalUser);
REFLECTION_END();

// Class registrar (see Instance.cpp/Service.cpp note).
namespace RBX {

}

namespace RBX {

	std::string BaseScript::adminScriptsPath;	// definition (2016 home; InitFunc_122 TU)

	const boost::flyweight<ProtectedString>& Script::emptyScriptCode()
	{
		return s_emptyScriptCode;
	}

	const boost::flyweight<ProtectedString>& Script::getDefaultScriptCode()
	{
		return s_defaultScriptCode;
	}

	// mac: 0x182DA4 (batch742:280-294)
	// FUNCTION: PLAYER 0x006692c0
	// FUNCTION: STUDIO 0x0077a1b0
	bool Script::isRobloxScript()
	{
		if (scriptId.isNull())
			return embeddedSource.ready && embeddedSource.unknown135;
		return true;
	}

	Script::~Script()
	{
	}

	// mac: 0x182DE2 (batch768:170-179): reference return.
	// FUNCTION: PLAYER 0x00669300
	// FUNCTION: STUDIO 0x0077a1f0
	const std::string& Script::requestHash()
	{
		if (scriptId.isNull())
			return embeddedSource.hash;
		return BaseScript::emptyString;
	}

	// mac: 0x182E06 (batch769:1159-1180, eighth era): the persistent-cost payload is
	// the code string, counted only for embedded scripts (scriptId empty --
	// linked scripts carry no source payload). ready&&!fresh reads the empty
	// static PS (the getEmbeddedCodeSafe guard arm, dword_FADA1C landed as
	// ProtectedString::emptyString); otherwise embeddedSource.source. The
	// length adder is Instance::computeStringCost (selects >= 1).
	// STUB: PLAYER 0x0066a510
	// STUB: STUDIO 0x0077b2f0
	int Script::getPersistentDataCost() const
	{
		return Instance::getPersistentDataCost() + (scriptId.isNull()
			? computeStringCost(getSafeCode().get().getStringForImmediateUse()) : 0);
	}

	// mac: 0x18290E (batch768:141-160)
	// FUNCTION: PLAYER 0x0066d500
	// FUNCTION: STUDIO 0x0077e2b0
	void Script::preloadCode()
	{
		if (scriptId.isNull()
			&& Network::Players::frontendProcessing(this)
			&& Network::Players::backendProcessing(this))
		{
			requestCode(NULL);	/* result discarded (2013 flyweight warm-up; port discards the plain copy) */
		}
		else
		{
			BaseScript::preloadCode();
		}
	}

	// mac: 0x180F08 (batch747:468-504): three-literal blacklist (values below are the
	// binary's exact find arguments, lengths 15/48/62 -- each literal is verbatim).
	// STUB: PLAYER 0x0066e580
	// STUB: STUDIO 0x0077f2e0
	void Script::setEmbeddedCode(const ProtectedString& code)
	{
		if (code.getStringForImmediateUse().find("Death to roblox") != std::string::npos
			|| code.getStringForImmediateUse().find("string.reverse(calco[2] .. calco[3] .. calco[16]") != std::string::npos
			|| code.getStringForImmediateUse().find("fade playername --this fades the player named playername a bit") != std::string::npos)
		{
			embeddedSource.ready = true;
			embeddedSource.fresh = false;
			return;
		}
		if (!(embeddedSource.source.get() == code))
		{
			embeddedSource.setCode(boost::flyweight<ProtectedString>(code), false);
			restartScript();
			raisePropertyChanged(prop_EmbeddedSourceCode);
		}
	}

	// mac: 0x182F18 ("GetHash" BoundFuncDesc, InitFunc_122)
	std::string Script::getHashSlow()
	{
		return scriptId.isNull() ? embeddedSource.hash : std::string();
	}

	// mac: 0x180E52 (batch747:507-535). Port comment: getter const-marked for the
	// reflection GetSet; CalculateHash is const in the port (loads only).
	const ProtectedString& Script::getEmbeddedCodeSafe() const
	{
		if (embeddedSource.ready && !embeddedSource.fresh)
			return ProtectedString::emptyString;

		if (!Network::Players::clientIsPresent(this) || embeddedSource.source == getDefaultScriptCode())
			return embeddedSource.source;

		std::string calcHash = embeddedSource.CalculateHash();
		if (calcHash.compare(embeddedSource.hash) != 0)
			return ProtectedString::emptyString;
		return embeddedSource.source;
	}

	// mac: 0x1812DC (batch768 disasm): BaseScript() -> Described fixes ->
	// setName("Script") -> boost::call_once(initStatics) -> embeddedSource.setCode(
	// getDefaultScriptCode(), true). (GCC ctor also left ES.requested unzeroed --
	// port value-inits it false, LOUD DELTA.)
	// FUNCTION: PLAYER 0x0066e970
	// FUNCTION: STUDIO 0x0077f6d0
	Script::Script()
	{
		setName("Script");
		boost::call_once(&initStatics, s_staticsOnce);
		embeddedSource.setCode(getDefaultScriptCode(), true);
	}

	// Instance.h:756 signature; 2013 guard body (checkpoint decode): an Embedded
	// source without a fresh hash serializes to nothing.
	XmlElement* Script::writeXml(const boost::function<bool(Instance*)>& isInScope, RBX::CreatorRole creatorRole)
	{
		if (embeddedSource.ready && !embeddedSource.fresh)
			return NULL;
		return Instance::writeXml(isInScope, creatorRole);
	}

	bool Script::askSetParent(const Instance* /*instance*/) const
	{
		return true;
	}

	// mac: 0x182D00 (batch742:216-257)
	// FUNCTION: PLAYER 0x0066ebe0
	// FUNCTION: STUDIO 0x0077f940
	BaseScript::Code Script::requestCode(ScriptInformationProvider* sip)
	{
		if (scriptId.isNull())
		{
			if (sip == NULL)
				sip = ServiceProvider::create<ScriptInformationProvider>(this);
			if (sip != NULL && embeddedSource.embeddedCodeIsReady(sip, this))
				return Code(true, embeddedSource.requestEmbeddedCode(sip, this));
			return Code();
		}
		return BaseScript::requestCode(sip);
	}

	// ------------------------------------------------------------------
	// EmbeddedSource
	// ------------------------------------------------------------------

	// `requested` is left as it was: the 2013 constructor doesn't write it (STUDIO 0x0077f730).
	Script::EmbeddedSource::EmbeddedSource()
		: ready(false)
		, fresh(false)
		, unknown135(false)
	{
	}

	// FUNCTION: PLAYER 0x0066d400
	// FUNCTION: STUDIO 0x0077e1b0
	void Script::EmbeddedSource::setCode(const boost::flyweight<ProtectedString>& code, bool updateHash)
	{
		source = code;
		ready = updateHash;
		fresh = updateHash;
		requested = false;
		hash = CalculateHash();
	}

	// STUB: PLAYER 0x00669260
	// STUB: STUDIO 0x0077a150
	const boost::flyweight<ProtectedString>& Script::getSafeCode() const
	{
		return !embeddedSource.ready || embeddedSource.fresh ? embeddedSource.source : s_emptyScriptCode;
	}

	// MD5 (batch770:329-342): MD5Hasher::create() -> addData(getStringForImmediateUse)
	// -> toString(); hasher deleted.
	// FUNCTION: PLAYER 0x0066a480
	// FUNCTION: STUDIO 0x0077b260
	std::string Script::EmbeddedSource::CalculateHash() const
	{
		boost::scoped_ptr<MD5Hasher> hasher(MD5Hasher::create());
		hasher->addData(source.get().getStringForImmediateUse());
		return hasher->toString();
	}

	// STUB: PLAYER 0x0066dff0
	// STUB: STUDIO 0x0077ed50
	bool Script::EmbeddedSource::embeddedCodeIsReady(ScriptInformationProvider* sip, Script* script)
	{
		if (source == s_emptyScriptCode || source == s_defaultScriptCode)
			return true;
		if (!ready)
		{
			if (sip != NULL && sip->isEnabled())
			{
				if (!requested)
				{
					requested = true;
					sip->getScriptInfo(hash, DFFlag::GetAccurateScriptInfoResultsFromScriptContext, 0.0f,
						boost::bind(&Script::SaveScriptInfoHelper, weak_from(DataModel::get(script)), weak_from(script),
							hash, _1, _2, _3, _5), false);
				}
			}
			else
			{
				ready = true;
				fresh = true;
			}
		}
		return ready;
	}

	// FUNCTION: PLAYER 0x0066e180
	// FUNCTION: STUDIO 0x0077eee0
	const boost::flyweight<ProtectedString>& Script::EmbeddedSource::requestEmbeddedCode(ScriptInformationProvider* sip, Script* script)
	{
		if (source == s_emptyScriptCode || source == s_defaultScriptCode)
			return source;
		if (embeddedCodeIsReady(sip, script) && fresh)
		{
			if (hash == CalculateHash())
				return source;
			if (boost::shared_ptr<DataModel> dataModel = shared_from(DataModel::get(script)))
				dataModel->submitTask(boost::bind(&reportChangedCode, boost::weak_ptr<DataModel>(dataModel)), DataModelJob::Write);
		}
		return s_emptyScriptCode;
	}

	// FUNCTION: PLAYER 0x00669e70
	// STUB: STUDIO 0x0077ac70
	void Script::saveScriptInfo(
		boost::weak_ptr<Script> weakScript,
		std::string hash,
		ScriptInformationProvider::RequestResult requestResult,
		bool flagOne,
		bool flagTwo,
		bool flagThree)
	{
		if (boost::shared_ptr<Script> script = weakScript.lock())
		{
			if (script->embeddedSource.hash == hash)
			{
				if (requestResult == 1 || requestResult == 3)
				{
					script->embeddedSource.fresh = !flagOne;
					script->embeddedSource.unknown135 = flagThree;
				}
				else
					script->embeddedSource.fresh = true;
				script->embeddedSource.ready = true;
			}
		}
	}

	// Result 3 comes back on the calling thread; every other one goes through a write job.
	// FUNCTION: PLAYER 0x0066dc10
	// FUNCTION: STUDIO 0x0077e970
	void Script::SaveScriptInfoHelper(
		boost::weak_ptr<DataModel> weakDataModel,
		boost::weak_ptr<Script> script,
		std::string hash,
		ScriptInformationProvider::RequestResult requestResult,
		bool flagOne,
		bool flagTwo,
		bool flagThree)
	{
		if (requestResult == 3)
			saveScriptInfo(script, hash, requestResult, flagOne, flagTwo, flagThree);
		else if (boost::shared_ptr<DataModel> dataModel = weakDataModel.lock())
			dataModel->submitTask(boost::bind(&Script::saveScriptInfo, script, hash, requestResult, flagOne, flagTwo, flagThree),
				DataModelJob::Write);
	}

} // namespace RBX

#include "decomp.h"
// Reflection descriptors, from the 2013 initializers (names, categories, flags, defaults and security are
// the constructor arguments; signatures are the descriptors' RTTI).
namespace RBX {
static Reflection::BoundFuncDesc<Script, std::string()> func_GetHash(&Script::getHash, "GetHash", Security::RobloxPlace);

// FUNCTION: PLAYER 0x00669210
// FUNCTION: STUDIO 0x0077a110
std::string Script::getHash()
{
	if (scriptId.isNull())
		return embeddedSource.hash;
	return std::string();
}
}
