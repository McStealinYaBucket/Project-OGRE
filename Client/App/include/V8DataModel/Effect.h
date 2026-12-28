#pragma once

// V8DataModel/Effect.h -- October 2013: the marker base of the rendered effects (2016 name). A vptr and a virtual
// destructor (0x009db820 STUDIO); Light keeps it at +0x60.
namespace RBX {

	class Effect
	{
	public:
		virtual ~Effect() {}
	};

} // namespace RBX
