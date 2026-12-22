// kre1zy

#include "Blueprint/EventChannelBlueprintLibrary.h"
#include "Core/EventSubsystem.h"

FEventChannelBPHandle UEventChannelBlueprintLibrary::ListenForEvent(const UObject* WorldContextObject, FGameplayTag Channel, FEventChannelDynamicCallback OnEvent)
{
	FEventChannelBPHandle Result;
	
	UEventSubsystem* EvSys = UEventSubsystem::Get(WorldContextObject);
	if (!EvSys || !OnEvent.IsBound())
	{
		UE_LOG(LogEventChannel, Warning, TEXT("ListenForEvent ignorado: channel no disponible o evento sin conectar"));
		return Result;
	}
	
	UObject* Owner = OnEvent.GetUObject();
	
	const FEventChannelHandle Handle = EvSys->Subscribe(Channel, Owner, [OnEvent](FGameplayTag InChannel, const FInstancedStruct& Event)
	{
		OnEvent.ExecuteIfBound(InChannel, Event);
	});
	
	Result.Channel = Handle.Channel;
	Result.ID = static_cast<int32>(Handle.ID);
	return Result;
}

void UEventChannelBlueprintLibrary::StopListening(const UObject* WorldContextObject, FEventChannelBPHandle& Handle)
{
	if (!Handle.IsValid()) return;
	
	if (UEventSubsystem* EvSys = UEventSubsystem::Get(WorldContextObject))
	{
		FEventChannelHandle Native;
		Native.Channel = Handle.Channel;
		Native.ID = static_cast<uint32>(Handle.ID);
		EvSys->Unsubscribe(Native);
	}
	
	Handle = FEventChannelBPHandle();
}

void UEventChannelBlueprintLibrary::StopListeningAll(const UObject* WorldContextObject, UObject* Owner)
{
	if (UEventSubsystem* EvSys = UEventSubsystem::Get(WorldContextObject))
	{
		EvSys->UnsubscribeAll(Owner);
	}
}

void UEventChannelBlueprintLibrary::BroadcastEvent(const UObject* WorldContextObject, FGameplayTag Channel, const FInstancedStruct& Payload)
{
	if (UEventSubsystem* EvSys = UEventSubsystem::Get(WorldContextObject))
	{
		EvSys->Broadcast(Channel, WorldContextObject, Payload);
	}
}

void UEventChannelBlueprintLibrary::BroadcastEventWithoutEvent(const UObject* WorldContextObject, FGameplayTag Channel)
{
	if (UEventSubsystem* EvSys = UEventSubsystem::Get(WorldContextObject))
	{
		EvSys->Broadcast(Channel, WorldContextObject);
	}
}

FInstancedStruct UEventChannelBlueprintLibrary::MakeIntPayload(int Value)
{
	FEventIntPayload Wrapper;
	Wrapper.Value = Value;
	return FInstancedStruct::Make(Wrapper);
}

bool UEventChannelBlueprintLibrary::GetIntPayload(const FInstancedStruct& Payload, int& OutValue)
{
	if (const FEventIntPayload* Wrapper = Payload.GetPtr<FEventIntPayload>())
	{
		OutValue = Wrapper->Value;
		return true;
	}
	OutValue = 0;
	return false;
}

FInstancedStruct UEventChannelBlueprintLibrary::MakeBoolPayload(bool Value)
{
	FEventBoolPayload Wrapper;
	Wrapper.Value = Value;
	return FInstancedStruct::Make(Wrapper);
}

bool UEventChannelBlueprintLibrary::GetBoolPayload(const FInstancedStruct& Payload, bool& OutValue)
{
	if (const FEventBoolPayload* Wrapper = Payload.GetPtr<FEventBoolPayload>())
	{
		OutValue = Wrapper->Value;
		return true;
	}
	OutValue = false;
	return false;
}

FInstancedStruct UEventChannelBlueprintLibrary::MakeFloatPayload(float Value)
{
	FEventFloatPayload Wrapper;
	Wrapper.Value = Value;
	return FInstancedStruct::Make(Wrapper);
}

bool UEventChannelBlueprintLibrary::GetFloatPayload(const FInstancedStruct& Payload, float& OutValue)
{
	if (const FEventFloatPayload* Wrapper = Payload.GetPtr<FEventFloatPayload>())
	{
		OutValue = Wrapper->Value;
		return true;
	}
	OutValue = 0.f;
	return false;
}

FInstancedStruct UEventChannelBlueprintLibrary::MakeStringPayload(FString Value)
{
	FEventStringPayload Wrapper;
	Wrapper.Value = Value;
	return FInstancedStruct::Make(Wrapper);
}

bool UEventChannelBlueprintLibrary::GetStringPayload(const FInstancedStruct& Payload, FString& OutValue)
{
	if (const FEventStringPayload* Wrapper = Payload.GetPtr<FEventStringPayload>())
	{
		OutValue = Wrapper->Value;
		return true;
	}
	return false;
}

FInstancedStruct UEventChannelBlueprintLibrary::MakeVectorPayload(FVector Value)
{
	FEventVectorPayload Wrapper;
	Wrapper.Value = Value;
	return FInstancedStruct::Make(Wrapper);
}

bool UEventChannelBlueprintLibrary::GetVectorPayload(const FInstancedStruct& Payload, FVector& OutValue)
{
	if (const FEventVectorPayload* Wrapper = Payload.GetPtr<FEventVectorPayload>())
	{
		OutValue = Wrapper->Value;
		return true;
	}
	OutValue = FVector::ZeroVector;
	return false;
}

FInstancedStruct UEventChannelBlueprintLibrary::MakeEventPayload(const int32& Value)
{
	check(0);
	return FInstancedStruct();
}

DEFINE_FUNCTION(UEventChannelBlueprintLibrary::execMakeEventPayload)
{
	Stack.MostRecentPropertyAddress = nullptr;
	Stack.MostRecentPropertyContainer = nullptr;
	Stack.StepCompiledIn<FStructProperty>(nullptr);
	const void* InPtr = Stack.MostRecentPropertyAddress;
	const FStructProperty* InProp = CastField<FStructProperty>(Stack.MostRecentProperty);
	
	P_FINISH;
	
	P_NATIVE_BEGIN;
	*static_cast<FInstancedStruct*>(RESULT_PARAM) = Generic_MakeEventPayload(InProp, InPtr);
	P_NATIVE_END;
}

FInstancedStruct UEventChannelBlueprintLibrary::Generic_MakeEventPayload(const FStructProperty* InProp, const void* InPtr)
{
	FInstancedStruct Result;
	if (InProp && InPtr)
	{
		Result.InitializeAs(InProp->Struct, static_cast<const uint8*>(InPtr));
	}
	return Result;
}

bool UEventChannelBlueprintLibrary::GetEventPayload(const FInstancedStruct& Payload, int32& OutEvent)
{
	check(0);
	return false;
}

DEFINE_FUNCTION(UEventChannelBlueprintLibrary::execGetEventPayload)
{
	P_GET_STRUCT_REF(FInstancedStruct, Payload);
	
	Stack.MostRecentPropertyAddress = nullptr;
	Stack.MostRecentPropertyContainer = nullptr;
	Stack.StepCompiledIn<FStructProperty>(nullptr);
	void* OutPtr = Stack.MostRecentPropertyAddress;
	const FStructProperty* OutProp = CastField<FStructProperty>(Stack.MostRecentProperty);
	
	P_FINISH;
	
	bool bSuccess = false;
	P_NATIVE_BEGIN;
	bSuccess = Generic_GetEventPayload(Payload, OutProp, OutPtr);
	P_NATIVE_END;
	
	*static_cast<bool*>(RESULT_PARAM) = bSuccess;
}

bool UEventChannelBlueprintLibrary::Generic_GetEventPayload(const FInstancedStruct& Payload, const FStructProperty* OutProp, void* OutPtr)
{
	if (!OutProp || !OutPtr || !Payload.IsValid()) return false;
	
	const UScriptStruct* Wanted = OutProp->Struct;
	const UScriptStruct* Actual = Payload.GetScriptStruct();
	if (!Wanted || !Actual || !Actual->IsChildOf(Wanted)) return false;
	
	Wanted->CopyScriptStruct(OutPtr, Payload.GetMemory());
	return true;
}
