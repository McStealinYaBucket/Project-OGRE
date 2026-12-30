/* V8DataModel/ScriptService.h -- October 2013. Not the later class: it keeps the scripts blocked in WaitForChild (vftable STUDIO 0x00bf55f4). */
#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"
#include "rbx/signal.h"

#include <boost/function.hpp>
#include <string>
#include <vector>

namespace RBX {

	extern const char* const sScriptService;

	class ScriptService
		: public DescribedNonCreatable<ScriptService, Instance, sScriptService>
		, public Service
	{
	public:
		void waitForChild(boost::weak_ptr<Instance> parent, std::string childName,
			boost::function<void(boost::shared_ptr<Instance>)> resumeFunction, boost::function<void(std::string)> errorFunction);

	private:
		// 0x70 bytes; dtor STUDIO 0x00934190.
		struct Info
		{
			boost::weak_ptr<Instance> parent;										// 0x00
			std::string childName;													// 0x08
			boost::function<void(boost::shared_ptr<Instance>)> resumeFunction;		// 0x28
			boost::function<void(std::string)> errorFunction;						// 0x48
			rbx::signals::scoped_connection connection;								// 0x68
		};
		std::vector<boost::shared_ptr<Info> > waiting;								// 0x64

		void onChildAdded(boost::shared_ptr<Instance> child);
	};

} // namespace RBX
