/* RobloxStudio/CSGOperations.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */
/* Copyright 2014 ROBLOX Corporation, All Rights Reserved */
#pragma once
#include "rbx/boost.hpp"
#include <boost/unordered_map.hpp>
#include <vector>
#include "util/Extents.h"
#include "v8tree/Instance.h"

namespace RBX
{
class DataModel;
class PartInstance;

class NegateOperation;


typedef void (*MessageCallback)( const char* title, const char* msg );

class CSGOperations
{
public:
    
    



    bool doNegate(
        Instances::const_iterator start,
        Instances::const_iterator end,
        Instances& toSelect );
    bool doSeparate(
        Instances::const_iterator start,
        Instances::const_iterator end,
        Instances& ungroupedItems );

private:
    DataModel* mDatamodel;
    MessageCallback operationFailed;

    



    bool setNegateMesh(shared_ptr<NegateOperation> negateOperation, shared_ptr<Instance> instance );
    
    bool negateSelection(Instances& toRemove,
                        Instances& toSelect,
                        Instances::const_iterator start, 
                        Instances::const_iterator end);
    bool separate(const shared_ptr<Instance>& wInstance,
                  Instances& separatedItems,
                  Instances& itemsToDelete);
    
    
    void resetInstanceCFrame(Instances::const_iterator start,
                             Instances::const_iterator end,
                             boost::unordered_map<boost::shared_ptr<Instance>, CoordinateFrame> originalCFrames);
    void warnIfChildInstances(shared_ptr<PartInstance> partInstance, const std::string& operationType);
	Instance* getCommonParentOrWorkspace(Instances::const_iterator start, Instances::const_iterator end);
    static const char* unionFailedMsg;
};
}
