// kre1zy

#pragma once

#include "CoreMinimal.h"
#include "PlayerDeathEventPayload.generated.h"

USTRUCT(BlueprintType)
struct EVENTSYSTEM_API FPlayerDeathEventPayload
{
    GENERATED_BODY()
    
    UPROPERTY(BlueprintReadWrite, Category = "Event")
    TWeakObjectPtr<AActor> Victim;
    
    UPROPERTY(BlueprintReadWrite, Category = "Event")
    TWeakObjectPtr<AActor> Killer;
    
    UPROPERTY(BlueprintReadWrite, Category = "Event")
    FString Comment;
};
