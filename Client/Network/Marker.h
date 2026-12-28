/* Marker.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
#pragma once

#include "V8Tree/Instance.h"

namespace RBX { 
	namespace Network {

extern const char* const sMarker;

class Marker
	: public RBX::DescribedNonCreatable<Marker, Instance, sMarker>
{
	bool returned;	// == the marker has made the round-trip
public:
	Marker();
	const long id;
	rbx::signal<void()> receivedSignal;
	void fireReturned();
};


	}
}

