// Viva Cristo Rey.


#include "Survhor/Public/Characters/SHPlayerCharacter.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Survhor/Public/DataAssets/Player/SHInputDataConfig.h"


ASHPlayerCharacter::ASHPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASHPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (!IsValid(PlayerInputComponent) || !IsValid(InputData))
		return;
	
	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		APlayerController* PC = Cast<APlayerController>(GetController());
		UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
		
		Subsystem->ClearAllMappings();
		Subsystem->AddMappingContext(MappingContext, 1);
		
		Input->BindAction(InputData->Move, ETriggerEvent::Triggered, this, &ASHPlayerCharacter::Move);
		Input->BindAction(InputData->Run, ETriggerEvent::Started, this, &ASHPlayerCharacter::Run);
		Input->BindAction(InputData->Run, ETriggerEvent::Completed, this, &ASHPlayerCharacter::Run);
		Input->BindAction(InputData->QuickTurn, ETriggerEvent::Started, this, &ASHPlayerCharacter::QuickTurn);
		Input->BindAction(InputData->Interact, ETriggerEvent::Started, this, &ASHPlayerCharacter::Interact);
		Input->BindAction(InputData->ToggleFlashlight, ETriggerEvent::Started, this, &ASHPlayerCharacter::ToggleFlashlight);
		Input->BindAction(InputData->ChargeFlashlight, ETriggerEvent::Started, this, &ASHPlayerCharacter::ChargeFlashlight);
		Input->BindAction(InputData->ToggleInventory, ETriggerEvent::Started, this, &ASHPlayerCharacter::ToggleInventory);
		Input->BindAction(InputData->Push, ETriggerEvent::Started, this, &ASHPlayerCharacter::Push);
		Input->BindAction(InputData->Stomp, ETriggerEvent::Started, this, &ASHPlayerCharacter::Stomp);
		Input->BindAction(InputData->PrimaryAction, ETriggerEvent::Started, this, &ASHPlayerCharacter::PrimaryAction);
		Input->BindAction(InputData->PrimaryAction, ETriggerEvent::Completed, this, &ASHPlayerCharacter::PrimaryAction);
		Input->BindAction(InputData->SecondaryAction, ETriggerEvent::Triggered, this, &ASHPlayerCharacter::SecondaryAction);
		Input->BindAction(InputData->Pause, ETriggerEvent::Triggered, this, &ASHPlayerCharacter::TogglePause);
	}
}

void ASHPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	bUseControllerRotationYaw = bUseTankControls;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = !bUseTankControls;
}

void ASHPlayerCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D AxisValue = Value.Get<FVector2D>();
	if (AxisValue.IsNearlyZero(/** Add stick dead zone range */))
		return;
	
	if (bUseTankControls)
	{
		FRotator Rotation = GetController()->GetControlRotation();
		Rotation.Yaw += AxisValue.X * RotationSpeed * GetWorld()->GetDeltaSeconds();
		GetController()->SetControlRotation(Rotation);
		
		// Change for deadzone value
		if (AxisValue.Y > 0.25)
		{
			AddMovementInput(GetActorForwardVector(), 1.0f, false);
		}
		else if (AxisValue.Y < -0.25)
		{
			AddMovementInput(-GetActorForwardVector(), BackwardsMovementMultiplier, false);
		}
		return;
	}
	
	//TODO Usar Yaw Rotation de la camara
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	AddMovementInput(ForwardDirection, AxisValue.Y);
	AddMovementInput(RightDirection, AxisValue.X);
}

void ASHPlayerCharacter::Run(const FInputActionValue& Value)
{
	const bool bIsRunning = Value.Get<bool>();
	UCharacterMovementComponent* CharMovement = GetCharacterMovement();
	
	UE_LOG(LogTemp, Warning, TEXT("Run is: %s"), bIsRunning ? TEXT("true") : TEXT("false"));
	bIsRunning ? CharMovement->MaxWalkSpeed = RunSpeed : CharMovement->MaxWalkSpeed = WalkSpeed;
}

void ASHPlayerCharacter::QuickTurn(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::Interact(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::ToggleFlashlight(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::ChargeFlashlight(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::ToggleInventory(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::Push(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::Stomp(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::PrimaryAction(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::SecondaryAction(const FInputActionValue& Value)
{
}

void ASHPlayerCharacter::TogglePause(const FInputActionValue& Value)
{
}


