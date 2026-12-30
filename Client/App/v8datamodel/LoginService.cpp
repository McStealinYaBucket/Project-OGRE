/* App/v8datamodel/LoginService.cpp -- October 2013, from the 2013 bytes. */

#include "stdafx.h"

#include "V8DataModel/LoginService.h"
#include "Network/Players.h"

namespace RBX
{
	const char* const sLoginService = "LoginService";

	static Reflection::BoundFuncDesc<LoginService, void()> func_PromptLogin(&LoginService::promptLogin, "PromptLogin", Security::Roblox);
	static Reflection::BoundFuncDesc<LoginService, void()> func_Logout(&LoginService::logout, "Logout", Security::Roblox);
	static Reflection::EventDesc<LoginService, void(std::string)> event_LoginSucceeded(&LoginService::loginSucceededSignal, "LoginSucceeded", "username", Security::Roblox);
	static Reflection::EventDesc<LoginService, void(std::string)> event_LoginFailed(&LoginService::loginFailedSignal, "LoginFailed", "loginError", Security::Roblox);

	RBX_REGISTER_CLASS(LoginService);

	LoginService::LoginService()
	{
		setName(sLoginService);
	}

	// STUB: STUDIO 0x0099e8c0
	void LoginService::promptLogin()
	{
		if (!Network::Players::frontendProcessing(this, true))
			throw std::runtime_error("LoginService:promptLogin() should only be accessed from a local script");
		promptLoginSignal();
	}

	// STUB: STUDIO 0x0099e940
	void LoginService::logout()
	{
		if (!Network::Players::frontendProcessing(this, true))
			throw std::runtime_error("LoginService:logout() should only be accessed from a local script");
		promptLogoutSignal();
	}

} // namespace RBX
