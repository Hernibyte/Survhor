// kre1zy

#pragma once

#include "CoreMinimal.h"
#include "ValueEvent.generated.h"

USTRUCT(BlueprintType)
struct EVENTSYSTEM_API FEventPayloadBase
{
    GENERATED_BODY()
    
};

USTRUCT(BlueprintType)
struct FEventIntPayload : public FEventPayloadBase
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Event")
    int Value = 0;
};

USTRUCT(BlueprintType)
struct FEventBoolPayload : public FEventPayloadBase
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Event")
    bool Value = false;
};

USTRUCT(BlueprintType)
struct FEventStringPayload : public FEventPayloadBase
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Event")
    FString Value;
};

USTRUCT(BlueprintType)
struct FEventFloatPayload : public FEventPayloadBase
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Event")
    float Value = 0.f;
};

USTRUCT(BlueprintType)
struct FEventVectorPayload : public FEventPayloadBase
{
    GENERATED_BODY()
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Event")
    FVector Value = FVector::ZeroVector;
};

template<typename T> struct TEventValueTraits;
template<> struct TEventValueTraits<int>     { using Payload = FEventIntPayload;    };
template<> struct TEventValueTraits<bool>    { using Payload = FEventBoolPayload;   };
template<> struct TEventValueTraits<float>   { using Payload = FEventFloatPayload;  };
template<> struct TEventValueTraits<FString> { using Payload = FEventStringPayload; };
template<> struct TEventValueTraits<FVector> { using Payload = FEventVectorPayload; };
