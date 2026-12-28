/* DebrisService.h -- October 2013. The March 2016 class; 2013 bytes decide what stays (wave 25). */
#pragma once
#include "V8Tree/Instance.h"

#include "V8Tree/Service.h"
#include <queue>

namespace RBX {

class TimerService;

extern const char* const sDebrisService;
	// VTABLE: PLAYER 0x00b78e44 RBX::Debugable
	// VTABLE: STUDIO 0x00c4c57c RBX::Debugable
	// SIZE 0x94
class DebrisService 
	: public DescribedNonCreatable<DebrisService, Instance, sDebrisService>
	, public Service
{	
private:
	typedef DescribedNonCreatable<DebrisService, Instance, sDebrisService> Super;
	std::queue<weak_ptr<Instance> > queue;
	int maxItems;
	bool legacyMaxItems;
	shared_ptr<TimerService> timer;
public:
	DebrisService();
	void addItem(shared_ptr<Instance> item, double lifetime);
	void setMaxItems(int value);
	int getMaxItems() const { return maxItems; }

	void setLegacyMaxItems(bool);
protected:
	virtual void onServiceProvider(ServiceProvider* oldProvider, ServiceProvider* newProvider);
private:
	void cleanup();

	public:	// 2013 has these too
		void addItem_reflected(boost::shared_ptr<RBX::Instance> arg1, double arg2);
		void addItem_reflected_2013(boost::shared_ptr<RBX::Instance> arg1, double arg2);
	};

}

// Template copies 2013 emitted for this class (kept from the earlier waves).
// clang-format off
// TEMPLATE: PLAYER 0x00844f60
// ??$?0V?$bind_t@XP6AXV?$weak_ptr@VInstance@RBX@@@boost@@@ZV?$list1@V?$value@V?$weak_ptr@VInstance@RBX@@@boost@@@_bi@boost@@@_bi@2@@_bi@boost@@@?$function0@X@boost@@QAE@V?$bind_t@XP6AXV?$weak_ptr@VInstance@RBX@@@boost@@@ZV?$list1@V?$value@V?$weak_ptr@VInstance@RBX@@@boost@@@_bi@boost@@@_bi@2@@_bi@1@H@Z
// TEMPLATE: PLAYER 0x008448e0
// TEMPLATE: STUDIO 0x0098a410
// ?_Tidy@?$deque@V?$weak_ptr@VInstance@RBX@@@boost@@V?$allocator@V?$weak_ptr@VInstance@RBX@@@boost@@@std@@@std@@IAEXXZ
// clang-format on
