// kre1zy

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "EventChannelTypes.h"
#include "Events/ValueEvent.h"
#include "EventSubsystem.generated.h"

UCLASS()
class EVENTSYSTEM_API UEventSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	static UEventSubsystem* Get(const UObject* WorldContext);
	
	virtual void Deinitialize() override;
	
	FEventChannelHandle Subscribe(FGameplayTag InChannel, UObject* InOwner, FEventChannelCallback InCallback);
	
	template<typename TEvent>
	FEventChannelHandle SubscribeTyped(FGameplayTag InChannel, UObject* InOwner, TFunction<void(const TEvent&)> InCallback)
	{
		return Subscribe(InChannel, InOwner, [Callback = MoveTemp(InCallback)](FGameplayTag, const FInstancedStruct& Event)
		{
			if (const TEvent* Typed = Event.GetPtr<TEvent>())
			{
				Callback(*Typed);
			}
		});
	}
	
	template<typename T>
	FEventChannelHandle SubscribeValue(FGameplayTag InChannel, UObject* InOwner, TFunction<void(const T&)> InCallback)
	{
		using FWrapper = typename TEventValueTraits<T>::Payload;
		
		return SubscribeTyped<FWrapper>(InChannel, InOwner, [Callback = MoveTemp(InCallback)](const FWrapper& Wrapper)
		{
			Callback(Wrapper.Value);
		});
	}
	
	void Unsubscribe(FEventChannelHandle InHandle);
	void UnsubscribeAll(UObject* InOwner);
	
	void Broadcast(FGameplayTag InChannel, const UObject* Sender, const FInstancedStruct& InPayload);
	
	template<typename TEvent>
	void BroadcastTyped(FGameplayTag InChannel, UObject* Sender, const TEvent& InPayload)
	{
		Broadcast(InChannel, Sender, FInstancedStruct::Make(InPayload));
	}
	
	template<typename T>
	void BroadcastValue(FGameplayTag InChannel, UObject* Sender, const T& InValue)
	{
		typename TEventValueTraits<T>::Payload Wrapper;
		Wrapper.Value = InValue;
		BroadcastTyped(InChannel, Sender, Wrapper);
	}
	
	void Broadcast(FGameplayTag InChannel, const UObject* Sender) { Broadcast(InChannel, Sender, FInstancedStruct()); }
	
private:
	
#if !UE_BUILD_SHIPPING
public:
	FString BuildDebugReport() const;
	
private:
	struct FEmitterStats { int32 Count = 0; double LastTime = 0.0; };
	TMap<FGameplayTag, TMap<FString, FEmitterStats>> EmitterHistory;
#endif
	
	void Dispatch(const FGameplayTag& InChannel, const FInstancedStruct& InPayload);
	
	TMap<FGameplayTag, TArray<FEventChannelSubscription>> Subscriptions;
	TArray<FEventChannelPendingEvent> PendingEvents;
	
	bool bIsDispatching = false;
	uint32 NextID = 1;
	
	static constexpr int32 MaxEventsPerFlush = 1000;
};
