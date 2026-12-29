#include "OanKhienHidingCabinet.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "OanKhienCharacterBase.h"

AOanKhienHidingCabinet::AOanKhienHidingCabinet()
{
	PrimaryActorTick.bCanEverTick = true;

	CabinetBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CabinetBody"));
	SetRootComponent(CabinetBody);

	PeekCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("PeekCamera"));
	PeekCamera->SetupAttachment(CabinetBody);
	PeekCamera->SetRelativeLocation(FVector(0.0f, -15.0f, 145.0f));
}

void AOanKhienHidingCabinet::OnInteract_Implementation(AActor* Interactor)
{
	if (bOccupied)
	{
		ExitCabinet();
		return;
	}

	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor);
	if (!Player)
	{
		return;
	}

	Occupant = Player;
	bOccupied = true;
	BreathRemaining = MaxHoldBreathSeconds;
	Player->bIsHiddenInCabinet = true;
	Player->SetLightMode(ELightToolMode::Off);
	if (UCharacterMovementComponent* Move = Player->GetCharacterMovement())
	{
		Move->DisableMovement();
	}
	if (APlayerController* PC = Cast<APlayerController>(Player->GetController()))
	{
		PC->SetViewTargetWithBlend(this, 0.35f);
	}
}

void AOanKhienHidingCabinet::ExitCabinet()
{
	if (Occupant.IsValid())
	{
		Occupant->bIsHiddenInCabinet = false;
		Occupant->bIsHoldingBreath = false;
		if (UCharacterMovementComponent* Move = Occupant->GetCharacterMovement())
		{
			Move->SetMovementMode(MOVE_Walking);
		}
		if (APlayerController* PC = Cast<APlayerController>(Occupant->GetController()))
		{
			PC->SetViewTargetWithBlend(Occupant.Get(), 0.35f);
		}
	}
	Occupant.Reset();
	bOccupied = false;
}

void AOanKhienHidingCabinet::SetPlayerHoldingBreath(bool bHold)
{
	if (Occupant.IsValid())
	{
		Occupant->bIsHoldingBreath = bHold && BreathRemaining > 0.0f;
	}
}

FText AOanKhienHidingCabinet::GetInteractPrompt_Implementation() const
{
	return bOccupied ? FText::FromString(TEXT("[E] Ra khỏi tủ")) : FText::FromString(TEXT("[E] Trốn vào tủ"));
}

void AOanKhienHidingCabinet::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bOccupied && Occupant.IsValid())
	{
		if (Occupant->bIsHoldingBreath)
		{
			BreathRemaining = FMath::Max(0.0f, BreathRemaining - DeltaTime);
			if (BreathRemaining <= 0.0f)
			{
				Occupant->bIsHoldingBreath = false;
			}
		}
		else
		{
			BreathRemaining = FMath::Min(MaxHoldBreathSeconds, BreathRemaining + DeltaTime * 2.0f);
		}
	}
}
