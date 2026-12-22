// kre1zy

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "StructUtils/InstancedStruct.h"

EVENTSYSTEM_API DECLARE_LOG_CATEGORY_EXTERN(LogEventChannel, Log, All);

using FEventChannelCallback = TFunction<void(FGameplayTag, const FInstancedStruct&)>;

struct FEventChannelHandle
{
	FGameplayTag Channel;
	uint32 ID = 0;
	
	bool IsValid() const { return ID != 0; }
	void Reset() { Channel = FGameplayTag(); ID = 0; }
};

struct FEventChannelSubscription
{
	uint32 ID = 0;
	TWeakObjectPtr<UObject> Owner;
	bool bHasOwner = false;
	FEventChannelCallback Callback;
	
	bool IsStale() const { return bHasOwner && !Owner.IsValid(); }
};

struct FEventChannelPendingEvent
{
	FGameplayTag Channel;
	FInstancedStruct Event;
};