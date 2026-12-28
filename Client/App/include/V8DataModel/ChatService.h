/* ChatService.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "V8Tree/Service.h"
#include "V8Tree/Instance.h"

namespace RBX {
	class PartInstance;

	extern const char *const sChatService ;

	class ChatService 
		: public DescribedCreatable<ChatService, Instance, sChatService, Reflection::ClassDescriptor::INTERNAL>
		, public Service
	{
	private:
		//- void gotFilteredStringSuccess(std::string response, Network::Player* player, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);
		void gotFilterStringError(std::string error, boost::function<void(std::string)> errorFunction);
	public:
		enum ChatColor
		{
			CHAT_BLUE,
			CHAT_GREEN,
			CHAT_RED
		};

		ChatService();

		void chat(shared_ptr<Instance> instance, std::string message, ChatService::ChatColor chatColor);

		void filterStringForPlayer(std::string stringToFilter, shared_ptr<Instance> playerToFilterFor, boost::function<void(std::string)> resumeFunction, boost::function<void(std::string)> errorFunction);

		rbx::remote_signal<void(shared_ptr<Instance>, std::string, ChatService::ChatColor)> chattedSignal;

	public:	// 2013 has these too
		void chat_reflected(boost::shared_ptr<RBX::Instance> arg1, std::string arg2, RBX::ChatService::ChatColor arg3);

	private:
		char m_unplaced[96];		// 2013 size (operator new); fields not placed
	};
}