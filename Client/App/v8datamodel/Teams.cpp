/* Teams.cpp -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#include "stdafx.h"

#include "v8tree/instance.h"
#include "v8tree/service.h"
#include "v8datamodel/teams.h"
#include "V8Datamodel/DataModel.h"
#include "network/player.h"
#include "network/players.h"
#include "v8DataModel/workspace.h"
#include "Humanoid/Humanoid.h"
#include <algorithm>
#include "V8DataModel/Team.h"
#include "Util/BrickColor.h"
#include "V8DataModel/Humanoid.h"
#include "decomp.h"
#include "decomp.h"


// Reflection descriptors, from the 2013 initializers
namespace RBX {
static Reflection::BoundFuncDesc<Teams, void()> teams_rebalanceTeamsFunction(&Teams::rebalanceTeams, "RebalanceTeams", Security::None);
static Reflection::BoundFuncDesc<Teams, boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const>()> func_teams(&Teams::getTeams, "GetTeams", Security::None);
}

namespace RBX {

const char *const sTeams = "Teams";


// FUNCTION: PLAYER 0x007a4f10
	// FUNCTION: STUDIO 0x008a3730
	Teams::Teams()
		: teams(Instances())	// non-NULL from the start
	{
		setName(sTeams);
	}
// FUNCTION: PLAYER 0x007a44f0
	// FUNCTION: STUDIO 0x008a2e00
	Teams::~Teams()
	{
	}



// onChildAdded 0x007a4790 / onChildRemoving 0x007a48c0 (97.9% / 97.4% when written as 2016's
	// teams.write() push_back / erase of shared_from(team); only call pairing differs) are kept
	// out: instantiating shared_from<Team> adds a name to our linker's one folded shared_from<>
	// body, and Instance::onAncestorChanged/onDescendantAdded and DataModel::onChildChanged then
	// lose their call pairing (measured 2026-11-13, P1). Bodies: scratchpad dm5b/Teams.cpp.withhooks.

	// FUNCTION: PLAYER 0x007a4ae0
	// FUNCTION: STUDIO 0x008a33d0
	bool Teams::isTeamGame()
	{
		/* returns true if any player is non-neutral */
		if (Network::Players* players = ServiceProvider::find<Network::Players>(this)) {
			for (unsigned int n = 0; n < players->numChildren(); n++)
			{
				Network::Player* p = Instance::fastDynamicCast<Network::Player>(players->getChild(n));
				if (p == NULL) continue; // only care about player objects
				if (p->neutral == false)
					return true;
			}
		}
		return false;
	}

void Teams::rebalanceTeams()
{
	// Do the elegant but slow thing - O(n^2)






















	
	/*
	Network::Players *players = ServiceProvider::find<Network::Players>(this);
	RBXASSERT(players);	

	for(unsigned int n = 0; n < players->numChildren(); n++)
	{
		Network::Player* p = Instance::fastDynamicCast<Network::Player>(players->getChild(n));
		p->setTeam(NULL);
		assignNewPlayerToTeam(p);
	}
	*/
}

// 2016 starts from BrickColor::brickGreen() (28, stored inline at 0x007a4fc9).
	// FUNCTION: PLAYER 0x007a4fc0
	// FUNCTION: STUDIO 0x008a37e0
	void Teams::assignNewPlayerToTeam(Network::Player* p)
	{
		BrickColor best = BrickColor::brick_28;
		int best_count = 10000;
		bool found = false;

		for (unsigned int i = 0; i < this->numChildren(); i++)
		{
			Team* child = Instance::fastDynamicCast<Team>(this->getChild(i));
			if (child != NULL) {
				if (child->getAutoAssignable() == true) {
					int count = getNumPlayersInTeam(child->getTeamColor());
					if (count < best_count) {
						best = child->getTeamColor();
						best_count = count;
						found = true;
					}
				}
			}
		}

		if (found)
		{
			p->setTeamColor(best);
			p->setNeutral(false);
		}
	}
















// STUB: PLAYER 0x007a4bf0
	// STUB: STUDIO 0x008a34e0
	int Teams::getNumPlayersInTeam(BrickColor color)
	{
		int result = 0;
		Network::Players* players = ServiceProvider::find<Network::Players>(this);
		RBXASSERT(players);	// 2013 line 97
		for (unsigned int n = 0; n < players->numChildren(); n++)
		{
			Network::Player* p = Instance::fastDynamicCast<Network::Player>(players->getChild(n));
			if (p == NULL) continue; // only care about player objects
			if (p->neutral == false && p->teamColor == color) result++;
		}
		return result;
	}

// FUNCTION: PLAYER 0x007a4d40
	// FUNCTION: STUDIO 0x008a3630
	bool Teams::teamExists(BrickColor color)
	{
		return (getTeamFromTeamColor(color) != NULL);
	}


// 2016 name and body; PLAYER bytes: the child loop with copy_on_write_ptr's asserts, Team
	// classDescriptor isA, then the out-of-line Team::getTeamColor 0x006aa0d0.
	// FUNCTION: PLAYER 0x007a4660
	// FUNCTION: STUDIO 0x008a2f50
	Team* Teams::getTeamFromTeamColor(BrickColor c)
	{
		for (unsigned int i = 0; i < numChildren(); i++)
		{
			Team* t = Instance::fastDynamicCast<Team>(getChild(i));
			if (t && t->getTeamColor() == c)
				return t;
		}
		return NULL;
	}

// 2013 reads Player +0x6c (neutral) and +0x68 (team color).
	// FUNCTION: PLAYER 0x007a4770
	// FUNCTION: STUDIO 0x008a3060
	Team* Teams::getTeamFromPlayer(Network::Player* p)
	{
		if (p->neutral)
			return NULL;
		return getTeamFromTeamColor(p->teamColor);
	}

BrickColor Teams::getUnusedTeamColor()
{
	BrickColor::Colors vec(BrickColor::allColors());
	
	BrickColor::Colors::iterator iter;

	for(iter = vec.begin(); iter != vec.end(); iter++)
	{
		BrickColor c = *iter;

		for(unsigned int i = 0; i < numChildren(); i ++)
		{
			if (Team *t = Instance::fastDynamicCast<Team>(getChild(i)))
				if (t->getTeamColor() == c) 
					vec.erase(iter);
		}
	}

	RBXASSERT(vec.size() > 0);

	return vec[rand() % vec.size()];
}

// STUB: PLAYER 0x007a5130
	// STUB: STUDIO 0x008a3950
	G3D::Color3 Teams::getTeamColorForHumanoid(Humanoid* h)
	{
		Network::Players* players = ServiceProvider::find<Network::Players>(this);
		RBXASSERT(players);	// 2013 line 160

		if (players)
		{
			for (unsigned int n = 0; n < players->numChildren(); n++)
			{
				if (Network::Player* p = Instance::fastDynamicCast<Network::Player>(players->getChild(n)))
					if (p->neutral == false)
						if (Instance* m = p->character.get())
							if (m->findFirstChildOfType<Humanoid>() == h)
								return p->getTeamColor().color3();
			}
		}
		return G3D::Color3::white();
	}

// STUB: PLAYER 0x007a4790
// STUB: STUDIO 0x008a3080
void Teams::onChildAdded(Instance* child)
{
	if (Team* t = Instance::fastDynamicCast<Team>(child))
	{
		boost::shared_ptr<Instances>& c = teams.write();
		c->push_back(shared_from(t));
	}
}

// STUB: PLAYER 0x007a48c0
// STUB: STUDIO 0x008a31b0
void Teams::onChildRemoving(Instance* child)
{
	if (Team* t = Instance::fastDynamicCast<Team>(child))
	{
		boost::shared_ptr<Instances>& c = teams.write();
		c->erase(std::find(c->begin(), c->end(), shared_from(t)));
	}
}

} // namespace

// Ours only (not in the 2016 file)
namespace RBX {
// FUNCTION: PLAYER 0x007a4610
	// FUNCTION: STUDIO 0x008a2f00
//- bool Teams::askAddChild(const Instance* child) const
//- {
//- STUB(0x7d000128);
//- }

//- boost::shared_ptr<std::vector<boost::shared_ptr<RBX::Instance>, std::allocator<boost::shared_ptr<RBX::Instance> > > const> Teams::getTeams()
//- {
//- STUB(0x7f00008a);
//- return teams.read();
//- }
}
