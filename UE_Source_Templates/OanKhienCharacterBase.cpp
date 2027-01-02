#include "OanKhienCharacterBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SpotLightComponent.h"
#include "RuleManagerComponent.h"
#include "InventoryComponent.h"
#include "EvidenceBoardComponent.h"
#include "RitualManagerComponent.h"
#include "OanKhienDynamicAudioManager.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienDoorActor.h"
#include "OanKhienSaltBarrierActor.h"
#include "OanKhienSnakeEntityCharacter.h"
#include "SnakeEntityAIController.h"
#include "OanKhienSettingsSubsystem.h"
#include "EngineUtils.h"
#include "Kismet/KismetMaterialLibrary.h"
#include "Kismet/GameplayStatics.h"

AOanKhienCharacterBase::AOanKhienCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetRootComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	LightLagArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("LightLagArm"));
	LightLagArm->SetupAttachment(FirstPersonCamera);
	LightLagArm->TargetArmLength = 0.0f;
	LightLagArm->bEnableCameraRotationLag = true;
	LightLagArm->CameraRotationLagSpeed = 12.0f;
	LightLagArm->bDoCollisionTest = false;

	HandLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("HandLight"));
	HandLight->SetupAttachment(LightLagArm);
	HandLight->SetVisibility(false);
	HandLight->SetOuterConeAngle(32.0f);
	HandLight->SetAttenuationRadius(1400.0f);

	RuleManager = CreateDefaultSubobject<URuleManagerComponent>(TEXT("RuleManager"));
	Inventory = CreateDefaultSubobject<UInventoryComponent>(TEXT("Inventory"));
	EvidenceBoard = CreateDefaultSubobject<UEvidenceBoardComponent>(TEXT("EvidenceBoard"));
	RitualManager = CreateDefaultSubobject<URitualManagerComponent>(TEXT("RitualManager"));
	DynamicAudio = CreateDefaultSubobject<UOanKhienDynamicAudioManager>(TEXT("DynamicAudio"));

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = WalkSpeed;
		Move->MaxWalkSpeedCrouched = CrouchSpeed;
		Move->NavAgentProps.bCanCrouch = true;
	}
}

void AOanKhienCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	if (RuleManager)
	{
		RuleManager->OnCurseChanged.AddDynamic(this, &AOanKhienCharacterBase::HandleCurseChanged);
	}
}

void AOanKhienCharacterBase::HandleCurseChanged(float NewCursePercent, float Delta)
{
	if (DynamicAudio)
	{
		DynamicAudio->UpdateIntensityByCurse(NewCursePercent);
	}
	if (GlobalMPC && GetWorld())
	{
		UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), GlobalMPC, FName("CurseIntensity"), FMath::Clamp(NewCursePercent / 100.0f, 0.0f, 1.0f));
	}
}

void AOanKhienCharacterBase::SetLightMode(ELightToolMode NewMode)
{
	if (NewMode != ELightToolMode::Off && BatteryPercent <= 0.0f)
	{
		LightMode = ELightToolMode::Off;
		HandLight->SetVisibility(false);
		return;
	}

	LightMode = NewMode;
	if (GlobalMPC && GetWorld())
	{
		const float UVVal = (LightMode == ELightToolMode::UVMode) ? 1.0f : 0.0f;
		UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), GlobalMPC, FName("UVIntensity"), UVVal);
	}
	switch (LightMode)
	{
	case ELightToolMode::Off:
		HandLight->SetVisibility(false);
		break;
	case ELightToolMode::Flashlight:
		HandLight->SetVisibility(true);
		HandLight->SetLightColor(FLinearColor(0.95f, 0.92f, 0.85f));
		HandLight->SetIntensity(4500.0f);
		HandLight->SetOuterConeAngle(30.0f);
		break;
	case ELightToolMode::UVMode:
		HandLight->SetVisibility(true);
		HandLight->SetLightColor(FLinearColor(0.42f, 0.05f, 1.0f));
		HandLight->SetIntensity(2600.0f);
		HandLight->SetOuterConeAngle(24.0f);
		break;
	case ELightToolMode::OilLamp:
		HandLight->SetVisibility(true);
		HandLight->SetLightColor(FLinearColor(1.0f, 0.58f, 0.20f));
		HandLight->SetIntensity(2200.0f);
		HandLight->SetOuterConeAngle(70.0f);
		break;
	}
}

bool AOanKhienCharacterBase::TryTriggerCameraFlash()
{
	if (FlashCooldownRemaining > 0.0f || BatteryPercent < 10.0f)
	{
		return false;
	}

	BatteryPercent = FMath::Max(0.0f, BatteryPercent - 10.0f);
	FlashCooldownRemaining = FlashCooldownSeconds;

	// Làm choáng thực thể phía trước mặt trong phạm vi 900cm và góc nón ~45 độ
	if (FirstPersonCamera && GetWorld())
	{
		const FVector CamLoc = FirstPersonCamera->GetComponentLocation();
		const FVector CamFwd = FirstPersonCamera->GetForwardVector();
		for (TActorIterator<AOanKhienSnakeEntityCharacter> It(GetWorld()); It; ++It)
		{
			if (AOanKhienSnakeEntityCharacter* Entity = *It)
			{
				const float Dist = FVector::Dist(CamLoc, Entity->GetActorLocation());
				const FVector Dir = (Entity->GetActorLocation() - CamLoc).GetSafeNormal();
				if (Dist <= 900.0f && FVector::DotProduct(CamFwd, Dir) > 0.70f)
				{
					if (ASnakeEntityAIController* AI = Cast<ASnakeEntityAIController>(Entity->GetController()))
					{
						AI->StunEntity(2.5f);
					}
				}
			}
		}
	}
	return true;
}

AActor* AOanKhienCharacterBase::TraceInteractable(float ReachDistance) const
{
	if (!FirstPersonCamera || !GetWorld())
	{
		return nullptr;
	}

	const FVector Start = FirstPersonCamera->GetComponentLocation();
	const FVector End = Start + FirstPersonCamera->GetForwardVector() * ReachDistance;
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
	{
		if (AActor* HitActor = Hit.GetActor())
		{
			if (HitActor->GetClass()->ImplementsInterface(UOanKhienInteractInterface::StaticClass()))
			{
				return HitActor;
			}
		}
	}
	return nullptr;
}

void AOanKhienCharacterBase::SetSprinting(bool bWantSprint)
{
	bIsSprinting = bWantSprint && Stamina > 5.0f && !bIsCrouched && !bIsHiddenInCabinet;
	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->MaxWalkSpeed = bIsSprinting ? SprintSpeed : WalkSpeed;
	}
}

void AOanKhienCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (FlashCooldownRemaining > 0.0f)
	{
		FlashCooldownRemaining = FMath::Max(0.0f, FlashCooldownRemaining - DeltaTime);
	}

	// Cập nhật Stamina chạy nhanh
	if (bIsSprinting && GetVelocity().Size2D() > 10.0f)
	{
		Stamina = FMath::Max(0.0f, Stamina - 18.0f * DeltaTime);
		if (Stamina <= 0.0f)
		{
			SetSprinting(false);
		}
	}
	else
	{
		Stamina = FMath::Min(100.0f, Stamina + 12.0f * DeltaTime);
	}

	// Pin đèn giảm nhẹ khi bật và chập chờn dưới 15%
	if (LightMode != ELightToolMode::Off)
	{
		const float DrainRate = (LightMode == ELightToolMode::UVMode) ? 1.8f : 0.8f;
		BatteryPercent = FMath::Max(0.0f, BatteryPercent - DrainRate * DeltaTime);
		if (BatteryPercent <= 0.0f)
		{
			SetLightMode(ELightToolMode::Off);
		}
		else if (BatteryPercent < 15.0f && HandLight)
		{
			const float Flicker = FMath::FRandRange(0.25f, 1.0f);
			HandLight->SetIntensity((LightMode == ELightToolMode::Flashlight ? 4500.0f : 2200.0f) * Flicker);
		}
	}

	UpdateProceduralHeadbob(DeltaTime);
}

void AOanKhienCharacterBase::UpdateProceduralHeadbob(float DeltaTime)
{
	if (!FirstPersonCamera || bIsHiddenInCabinet)
	{
		return;
	}

	bool bDisableBob = false;
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UOanKhienSettingsSubsystem* Settings = GI->GetSubsystem<UOanKhienSettingsSubsystem>())
		{
			bDisableBob = Settings->bReduceHeadbob;
		}
	}

	const float Speed2D = GetVelocity().Size2D();
	if (bDisableBob || Speed2D < 15.0f)
	{
		const FVector RestLoc = FMath::VInterpTo(FirstPersonCamera->GetRelativeLocation(), BaseCameraRelativeLoc, DeltaTime, 10.0f);
		FirstPersonCamera->SetRelativeLocation(RestLoc);
		return;
	}

	const float BobFreq = bIsSprinting ? 13.0f : (bIsCrouched ? 5.5f : 8.5f);
	const float BobAmpZ = bIsSprinting ? 3.2f : (bIsCrouched ? 1.1f : 2.0f);
	HeadbobPhase += DeltaTime * BobFreq;
	const FVector TargetLoc = BaseCameraRelativeLoc + FVector(0.0f, FMath::Cos(HeadbobPhase * 0.5f) * BobAmpZ * 0.6f, FMath::Sin(HeadbobPhase) * BobAmpZ);
	FirstPersonCamera->SetRelativeLocation(FMath::VInterpTo(FirstPersonCamera->GetRelativeLocation(), TargetLoc, DeltaTime, 16.0f));
}

bool AOanKhienCharacterBase::UseQuickSlot(int32 SlotIndex)
{
	switch (SlotIndex)
	{
	case 1:
		SetLightMode(LightMode == ELightToolMode::Flashlight ? ELightToolMode::Off : ELightToolMode::Flashlight);
		return true;
	case 2:
		SetLightMode(LightMode == ELightToolMode::UVMode ? ELightToolMode::Off : ELightToolMode::UVMode);
		return true;
	case 5: // Muối hột: Rải vạch muối chắn thực thể 4 giây ngay trước mặt
		if (Inventory && GetWorld() && Inventory->RemoveItem(FName("ITM_Salt"), 1))
		{
			const FVector SpawnLoc = GetActorLocation() + GetActorForwardVector() * 120.0f - FVector(0.0f, 0.0f, 80.0f);
			GetWorld()->SpawnActor<AOanKhienSaltBarrierActor>(AOanKhienSaltBarrierActor::StaticClass(), SpawnLoc, GetActorRotation());
			return true;
		}
		return false;
	case 6: // Tro bếp: Xóa Dấu mùi (Luật 4)
		if (Inventory && RuleManager && RuleManager->bScentMarked && Inventory->RemoveItem(FName("ITM_Ash"), 1))
		{
			RuleManager->ClearScentMark();
			return true;
		}
		return false;
	case 7: // Bùa cổ: Dán niêm phong cửa đang nhìn 25 giây
		if (AOanKhienDoorActor* Door = Cast<AOanKhienDoorActor>(TraceInteractable(250.0f)))
		{
			return Door->TryApplyTalismanSeal(this);
		}
		return false;
	default:
		return false;
	}
}
