/* Teams.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "Util/G3DCore.h"

#include "v8tree/instance.h"
#include "v8tree/service.h"
#include "v8datamodel/team.h"
#include "G3D/Color3.h"
#include "Util/BrickColor.h"

namespace RBX { 

	class Humanoid;

	namespace Network { class Player; }
	extern const char *const sTeams;

	// VTABLE: PLAYER 0x00b62794 RBX::Debugable
	// SIZE 0x6c
	class Teams
		: public DescribedCreatable<Teams, Instance, sTeams, Reflection::ClassDescriptor::PERSISTENT_HIDDEN>
		, public Service
	{
	public:
		Teams();
		~Teams();
		void assignNewPlayerToTeam(Network::Player *p);
		int getNumPlayersInTeam(BrickColor color);
		bool teamExists(BrickColor color);
		bool isTeamGame();
		void rebalanceTeams();
		BrickColor getUnusedTeamColor();
		Team *getTeamFromTeamColor(BrickColor c);
		Team *getTeamFromPlayer(Network::Player *p);

		shared_ptr<const Instances> getTeams() {return teams.read();}

		G3D::Color3 getTeamColorForHumanoid(Humanoid *h);
	
	private:
		copy_on_write_ptr<Instances> teams;

	protected:
		/*override*/ void onChildAdded(Instance* child);
		/*override*/ void onChildRemoving(Instance* child);
		/* override */ bool askAddChild(const Instance* child) const {return Instance::fastDynamicCast<Team>(child)!=NULL;}

	};

}

// Template copies 2013 emitted for this class (kept from the earlier waves).
// clang-format off
// TEMPLATE: PLAYER 0x007a44c0
// TEMPLATE: STUDIO 0x008a2dd0
// ??_E?$DescribedCreatable@VTeams@RBX@@VInstance@2@$E?sTeams@2@3QBDB$0L@$0A@@RBX@@WBM@AEPAXI@Z
// TEMPLATE: PLAYER 0x007a44d0
// TEMPLATE: STUDIO 0x008a2de0
// ??1?$Described@VTeams@RBX@@$E?sTeams@2@3QBDBV?$FactoryProduct@VTeams@RBX@@VInstance@2@$E?sTeams@2@3QBDBV32@@2@$0L@$0A@@Reflection@RBX@@UAE@XZ
// TEMPLATE: PLAYER 0x007a45e0
// ??_GTeams@RBX@@UAEPAXI@Z
// TEMPLATE: PLAYER 0x007a45a0
// TEMPLATE: STUDIO 0x008a2eb0
// ??_ETeams@RBX@@WBI@AEPAXI@Z
// TEMPLATE: PLAYER 0x007a45b0
// TEMPLATE: STUDIO 0x008a2ec0
// ??_ETeams@RBX@@WBM@AEPAXI@Z
// clang-format on
