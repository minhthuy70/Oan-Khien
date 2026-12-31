#include "OanKhienDoorActor.h"
#include "Components/StaticMeshComponent.h"
#include "OanKhienCharacterBase.h"
#include "InventoryComponent.h"
#include "RuleManagerComponent.h"
#include "TimerManager.h"

AOanKhienDoorActor::AOanKhienDoorActor()
{
	PrimaryActorTick.bCanEverTick = true;

	HingeRoot = CreateDefaultSubobject<USceneComponent>(TEXT("HingeRoot"));
	SetRootComponent(HingeRoot);

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(HingeRoot);
}

void AOanKhienDoorActor::OnInteract_Implementation(AActor* Interactor)
{
	if (bSealedByTalisman)
	{
		return;
	}

	if (bRule3WindowActive)
	{
		bRule3WindowActive = false;
		if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor))
		{
			if (Player->RuleManager)
			{
				Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R3_ThreeKnocks, 30.0f);
			}
		}
		TargetYaw = OpenAngleYaw;
		bIsOpen = true;
		return;
	}

	if (bIsLocked)
	{
		if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor))
		{
			if (Player->Inventory && RequiredKeyID != NAME_None && Player->Inventory->HasItem(RequiredKeyID))
			{
				Player->Inventory->RemoveItem(RequiredKeyID, 1);
				bIsLocked = false;
				if (DoorSaveID != NAME_None)
				{
					Player->UnlockedDoorIDs.Add(DoorSaveID);
				}
			}
			else
			{
				return;
			}
		}
	}

	bPeeking = false;
	bIsOpen = !bIsOpen;
	TargetYaw = bIsOpen ? OpenAngleYaw : 0.0f;
}

void AOanKhienDoorActor::OnSecondaryInteract_Implementation(AActor* Interactor, bool bPressed)
{
	if (bIsLocked || bSealedByTalisman || bIsOpen)
	{
		return;
	}

	if (bPressed && bRule3WindowActive)
	{
		bRule3WindowActive = false;
		if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor))
		{
			if (Player->RuleManager)
			{
				Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R3_ThreeKnocks, 30.0f);
			}
		}
		return;
	}

	bPeeking = bPressed;
	TargetYaw = bPeeking ? PeekAngleYaw : 0.0f;
}

FText AOanKhienDoorActor::GetInteractPrompt_Implementation() const
{
	if (bSealedByTalisman)
	{
		return FText::FromString(TEXT("Cửa đã niêm phong bằng Bùa cổ"));
	}
	if (bIsLocked)
	{
		return FText::FromString(TEXT("Đang khóa (Cần chìa khóa)"));
	}
	return bIsOpen ? FText::FromString(TEXT("[E] Đóng cửa")) : FText::FromString(TEXT("[E] Mở cửa | [Chuột phải] Hé nhìn"));
}

bool AOanKhienDoorActor::TryApplyTalismanSeal(AActor* Interactor)
{
	if (bSealedByTalisman)
	{
		return false;
	}
	if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor))
	{
		if (Player->Inventory && Player->Inventory->RemoveItem(FName("ITM_Talisman"), 1))
		{
			bIsOpen = false;
			bPeeking = false;
			TargetYaw = 0.0f;
			bSealedByTalisman = true;
			if (UWorld* World = GetWorld())
			{
				World->GetTimerManager().SetTimer(SealTimerHandle, this, &AOanKhienDoorActor::EndTalismanSeal, 25.0f, false);
			}
			return true;
		}
	}
	return false;
}

void AOanKhienDoorActor::EndTalismanSeal()
{
	bSealedByTalisman = false;
}

void AOanKhienDoorActor::TriggerThreeKnocksEvent(AActor* PlayerActor)
{
	if (bIsOpen || !PlayerActor)
	{
		return;
	}
	TrackedPlayer = PlayerActor;
	bRule3WindowActive = true;
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(Rule3TimerHandle, this, &AOanKhienDoorActor::EvaluateRule3, 5.0f, false);
	}
}

void AOanKhienDoorActor::EvaluateRule3()
{
	if (!bRule3WindowActive || !TrackedPlayer.IsValid())
	{
		bRule3WindowActive = false;
		return;
	}
	bRule3WindowActive = false;

	const float Dist = FVector::Dist(GetActorLocation(), TrackedPlayer->GetActorLocation());
	const FVector ToDoor = (GetActorLocation() - TrackedPlayer->GetActorLocation()).GetSafeNormal();
	const float Dot = FVector::DotProduct(TrackedPlayer->GetActorForwardVector(), ToDoor);

	if (Dist < 180.0f && Dot > 0.6f)
	{
		if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(TrackedPlayer.Get()))
		{
			if (Player->RuleManager)
			{
				Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R3_ThreeKnocks, 30.0f);
			}
		}
	}
}

void AOanKhienDoorActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!FMath::IsNearlyEqual(CurrentYaw, TargetYaw, 0.2f))
	{
		CurrentYaw = FMath::FInterpTo(CurrentYaw, TargetYaw, DeltaTime, 8.0f);
		HingeRoot->SetRelativeRotation(FRotator(0.0f, CurrentYaw, 0.0f));
	}
}
