// Viva Cristo Rey.

#pragma once

#include "CoreMinimal.h"
#include "SHCharacterBase.h"
#include "SHPlayerCharacter.generated.h"

struct FInputActionValue;
class USHInputDataConfig;
class UInputMappingContext;

UCLASS()
class SURVHOR_API ASHPlayerCharacter : public ASHCharacterBase
{
	GENERATED_BODY()

public:
	ASHPlayerCharacter();
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
	virtual void BeginPlay() override;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> MappingContext = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<USHInputDataConfig> InputData = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float WalkSpeed = 160.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
	float RunSpeed = 160.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Tank Controls")
	bool bUseTankControls = true;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Tank Controls")
	float BackwardsMovementMultiplier = 0.7f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement|Tank Controls")
	float RotationSpeed = 3.f;
	
private:
	/** ---------- Input functions ----------- */
	void Move(const FInputActionValue& Value);
	void Run(const FInputActionValue& Value);
	void QuickTurn(const FInputActionValue& Value);
	
	void Interact(const FInputActionValue& Value);
	void ToggleFlashlight(const FInputActionValue& Value);
	void ChargeFlashlight(const FInputActionValue& Value);
	void ToggleInventory(const FInputActionValue& Value);
	
	void Push(const FInputActionValue& Value);
	void Stomp(const FInputActionValue& Value);
	void PrimaryAction(const FInputActionValue& Value);
	void SecondaryAction(const FInputActionValue& Value);
	
	void TogglePause(const FInputActionValue& Value);
	/** ------- End Input Functions ---------- */
};
