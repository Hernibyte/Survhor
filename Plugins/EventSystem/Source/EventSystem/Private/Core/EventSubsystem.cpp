// kre1zy

#include "Core/EventSubsystem.h"
#include "Engine/Engine.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY(LogEventChannel);

UEventSubsystem* UEventSubsystem::Get(const UObject* WorldContext)
{
	if (!GEngine) return nullptr;
	const UWorld* World = GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::ReturnNull);
	return World ? World->GetSubsystem<UEventSubsystem>() : nullptr;
}

void UEventSubsystem::Deinitialize()
{
	Subscriptions.Empty();
	PendingEvents.Empty();
	bIsDispatching = false;
	Super::Deinitialize();
}

FEventChannelHandle UEventSubsystem::Subscribe(FGameplayTag InChannel, UObject* InOwner, FEventChannelCallback InCallback)
{
	if (!InChannel.IsValid() || !InCallback)
	{
		UE_LOG(LogEventChannel, Warning, TEXT("Subscribe ignorado: canal o callback invalido"));
		return FEventChannelHandle();
	}
	
	FEventChannelSubscription Sub;
	Sub.ID = NextID++;
	Sub.Owner = InOwner;
	Sub.bHasOwner = (InOwner != nullptr);
	Sub.Callback = MoveTemp(InCallback);
	
	Subscriptions.FindOrAdd(InChannel).Add(MoveTemp(Sub));
	
	FEventChannelHandle Handle;
	Handle.Channel = InChannel;
	Handle.ID = NextID - 1;
	return Handle;
}

void UEventSubsystem::Unsubscribe(FEventChannelHandle InHandle)
{
	if (!InHandle.IsValid()) return;
	
	if (TArray<FEventChannelSubscription>* List = Subscriptions.Find(InHandle.Channel))
	{
		List->RemoveAll([&InHandle](const FEventChannelSubscription& Sub){ return Sub.ID == InHandle.ID; });
	}
	InHandle.Reset();
}

void UEventSubsystem::UnsubscribeAll(UObject* InOwner)
{
	if (!InOwner) return;
	
	for (auto& Pair : Subscriptions)
	{
		Pair.Value.RemoveAll([InOwner](const FEventChannelSubscription& Sub)
		{
			return Sub.bHasOwner && Sub.Owner.Get() == InOwner;
		});
	}
}

void UEventSubsystem::Broadcast(FGameplayTag InChannel, const FInstancedStruct& InPayload)
{
	if (!InChannel.IsValid())
	{
		UE_LOG(LogEventChannel, Warning, TEXT("Broadcast ignorado: canal invalido"));
		return;
	}
	
	PendingEvents.Add({InChannel, InPayload});
	
	if (bIsDispatching) return;
	
	bIsDispatching = true;
	
	int32 Processed = 0;
	for (int32 i = 0; i < PendingEvents.Num(); i++)
	{
		if (Processed++ == MaxEventsPerFlush)
		{
			UE_LOG(LogEventChannel, Error, TEXT("Se supero el maximo de eventos por flush (%d). Posible loop de eventos"), MaxEventsPerFlush);
			break;
		}
		
		const auto [Channel, Event] = PendingEvents[i];
		Dispatch(Channel, Event);
	}
	
	PendingEvents.Reset();
	bIsDispatching = false;
}

void UEventSubsystem::Dispatch(const FGameplayTag& InChannel, const FInstancedStruct& InPayload)
{
	UE_LOG(LogEventChannel, Verbose, TEXT("Dispatch: %s"), *InChannel.ToString());
	
	const FGameplayTagContainer Tags = InChannel.GetGameplayTagParents();
	
	for (const FGameplayTag& Tag : Tags)
	{
		TArray<FEventChannelSubscription>* List = Subscriptions.Find(Tag);
		if (!List) continue;
		
		const TArray<FEventChannelSubscription> Snapshot = *List;
		
		for (const FEventChannelSubscription& Sub : Snapshot)
		{
			if (Sub.IsStale()) continue;
			Sub.Callback(InChannel, InPayload);
		}
		
		if (TArray<FEventChannelSubscription>* Current = Subscriptions.Find(Tag))
		{
			Current->RemoveAll([&InChannel](const FEventChannelSubscription& Sub) { return Sub.IsStale(); });
		}
	}
}
