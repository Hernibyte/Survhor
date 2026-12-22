// kre1zy

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GameplayTagContainer.h"
#include "StructUtils/InstancedStruct.h"
#include "EventChannelBlueprintLibrary.generated.h"

DECLARE_DYNAMIC_DELEGATE_TwoParams(FEventChannelDynamicCallback, FGameplayTag, Channel, const FInstancedStruct&, Event);

USTRUCT(BlueprintType)
struct EVENTSYSTEM_API FEventChannelBPHandle
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadOnly, Category = "Event Channel")
	FGameplayTag Channel;
	
	UPROPERTY(BlueprintReadOnly, Category = "Event Channel")
	int32 ID = 0;
	
	bool IsValid() const { return ID != 0; }
};

UCLASS()
class EVENTSYSTEM_API UEventChannelBlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (WorldContext = "WorldContextObject", Keywords = "listen subscribe bind event"))
	static FEventChannelBPHandle ListenForEvent(const UObject* WorldContextObject, UPARAM(meta = (Categorias = "Event")) FGameplayTag Channel, FEventChannelDynamicCallback OnEvent);
	
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (WorldContext = "WorldContextObject"))
	static void StopListening(const UObject* WorldContextObject, UPARAM(ref) FEventChannelBPHandle& Handle);
	
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (WorldContext = "WorldContextObject"))
	static void StopListeningAll(const UObject* WorldContextObject, UObject* Owner);
	
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (WorldContext = "WorldContextObject", Keywords = "send emit broadcast event"))
	static void BroadcastEvent(const UObject* WorldContextObject, UPARAM(meta = (Categories = "Event")) FGameplayTag Channel, const FInstancedStruct& Payload);
	
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (WorldContext = "WorldContextObject"))
	static void BroadcastEventWithoutEvent(const UObject* WorldContextObject, UPARAM(meta = (Categories = "Event")) FGameplayTag Channel);
	
	UFUNCTION(BlueprintPure, Category = "Event Channel")
	static FInstancedStruct MakeIntPayload(int Value);
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (ExpandBoolAsExecs = "ReturnValue"))
	static bool GetIntPayload(const FInstancedStruct& Payload, int& OutValue);
	
	UFUNCTION(BlueprintPure, Category = "Event Channel")
	static FInstancedStruct MakeBoolPayload(bool Value);
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (ExpandBoolAsExecs = "ReturnValue"))
	static bool GetBoolPayload(const FInstancedStruct& Payload, bool& OutValue);
	
	UFUNCTION(BlueprintPure, Category = "Event Channel")
	static FInstancedStruct MakeFloatPayload(float Value);
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (ExpandBoolAsExecs = "ReturnValue"))
	static bool GetFloatPayload(const FInstancedStruct& Payload, float& OutValue);
	
	UFUNCTION(BlueprintPure, Category = "Event Channel")
	static FInstancedStruct MakeStringPayload(FString Value);
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (ExpandBoolAsExecs = "ReturnValue"))
	static bool GetStringPayload(const FInstancedStruct& Payload, FString& OutValue);
	
	UFUNCTION(BlueprintPure, Category = "Event Channel")
	static FInstancedStruct MakeVectorPayload(FVector Value);
	UFUNCTION(BlueprintCallable, Category = "Event Channel", meta = (ExpandBoolAsExecs = "ReturnValue"))
	static bool GetVectorPayload(const FInstancedStruct& Payload, FVector& OutValue);
	
	UFUNCTION(BlueprintCallable, Category = "Event Channel")
	static bool IsEventHandleValid(const FEventChannelBPHandle& Handle) { return Handle.IsValid(); }
	
	UFUNCTION(BlueprintCallable, CustomThunk, Category = "Event Channel", meta = (CustomStructureParam = "Value", DisplayName = "Make Event Payload"))
	static FInstancedStruct MakeEventPayload(const int32& Value);
	DECLARE_FUNCTION(execMakeEventPayload);
	
	UFUNCTION(BlueprintCallable, CustomThunk, Category = "Event Channel", meta = (CustomStructureParam = "OutEvent", ExpandBoolAsExecs = "ReturnValue", DisplayName = "Get Event Payload"))
	static bool GetEventPayload(const FInstancedStruct& Payload, int32& OutEvent);
	DECLARE_FUNCTION(execGetEventPayload);
	
private:
	static FInstancedStruct Generic_MakeEventPayload(const FStructProperty* InProp, const void* InPtr);
	static bool Generic_GetEventPayload(const FInstancedStruct& Payload, const FStructProperty* OutProp, void* OutPtr);
};
