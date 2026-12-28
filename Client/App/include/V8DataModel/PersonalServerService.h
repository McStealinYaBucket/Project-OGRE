/* V8DataModel/PersonalServerService.h -- October 2013 STUB (minimal, unblocks DataModel).
   Evidence: ServiceProvider::create<PersonalServerService> from DataModel::initializeContents
     0x2D3336 (created in initializeContents.); "PersonalServerService" string in both 2013 PEs.
   Functionality + Service base carried from March 2016 conventions.
   TODO: full decompile.
   Original file: /Applications/buildAgent/work/fa0a2141fe3d2f4d/Client/App/v8datamodel/PersonalServerService.h */

#pragma once

#include "V8Tree/Instance.h"
#include "V8Tree/Service.h"

namespace RBX {

	extern const char* const sPersonalServerService;

	class PersonalServerService
		: public DescribedNonCreatable<PersonalServerService, Instance, sPersonalServerService>
		, public Service
	{
	public:
		enum PrivilegeType
		{
			PRIVILEGE_BANNED = 0,
			PRIVILEGE_VISITOR = 10,
			PRIVILEGE_MEMBER = 128,
			PRIVILEGE_ADMIN = 240,
			PRIVILEGE_OWNER = 255,
		};

		PersonalServerService() {}
	private:
		char unk_64[0x70];	// 2013 size 0xd4 (create<PersonalServerService>); fields not decompiled

	public:
		std::string getRoleSetsProperty() const;
		void setPersonalServerGetRankUrl(std::string arg1);
		void setPersonalServerSetRankUrl(std::string arg1);
		void setPersonalServerRoleSetsUrl(std::string arg1);
		void promote(boost::shared_ptr<RBX::Instance> arg1);
		void demote(boost::shared_ptr<RBX::Instance> arg1);
		void getRoleSets(int arg1, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void setRoleSets(std::string value);
	};

} // namespace RBX
