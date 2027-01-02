#include "OanKhienCharacterBase.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Components/SpotLightComponent.h"
#include "Components/InputComponent.h"
#include "Blueprint/UserWidget.h"
#include "RuleManagerComponent.h"
#include "InventoryComponent.h"
#include "EvidenceBoardComponent.h"
#include "OanKhienDynamicAudioManager.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienDoorActor.h"
#include "OanKhienSaltBarrierActor.h"
#include "OanKhienSnakeEntityCharacter.h"
#include "SnakeEntityAIController.h"
#include "OanKhienSettingsSubsystem.h"
#include "OanKhienHUDWidgetBase.h"
#include "OanKhienGameMode.h"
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
	if (RitualManager)
	{
		RitualManager->OnEndingTriggered.AddDynamic(this, &AOanKhienCharacterBase::HandleRitualEndingTriggered);
	}
	if (HUDWidgetClass && IsLocallyControlled())
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			ActiveHUDWidget = CreateWidget<UOanKhienHUDWidgetBase>(PC, HUDWidgetClass);
			if (ActiveHUDWidget)
			{
				ActiveHUDWidget->AddToViewport();
				ActiveHUDWidget->UpdateInteractPrompt(FText::GetEmpty(), false);
			}
		}
	}
}

void AOanKhienCharacterBase::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (!PlayerInputComponent)
	{
		return;
	}

	PlayerInputComponent->BindAxis("MoveForward", this, &AOanKhienCharacterBase::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AOanKhienCharacterBase::MoveRight);
	PlayerInputComponent->BindAxis("Turn", this, &AOanKhienCharacterBase::TurnInput);
	PlayerInputComponent->BindAxis("LookUp", this, &AOanKhienCharacterBase::LookUpInput);

	PlayerInputComponent->BindAction("Interact", IE_Pressed, this, &AOanKhienCharacterBase::HandleInteractInput);
	PlayerInputComponent->BindAction("SecondaryInteract", IE_Pressed, this, &AOanKhienCharacterBase::StartSecondaryInteract);
	PlayerInputComponent->BindAction("SecondaryInteract", IE_Released, this, &AOanKhienCharacterBase::StopSecondaryInteract);
	PlayerInputComponent->BindAction("Sprint", IE_Pressed, this, &AOanKhienCharacterBase::HandleSprintPressed);
	PlayerInputComponent->BindAction("Sprint", IE_Released, this, &AOanKhienCharacterBase::HandleSprintReleased);
	PlayerInputComponent->BindAction("Crouch", IE_Pressed, this, &AOanKhienCharacterBase::HandleCrouchToggle);
	PlayerInputComponent->BindAction("CameraFlash", IE_Pressed, this, &AOanKhienCharacterBase::HandleCameraFlashInput);
	PlayerInputComponent->BindAction("HoldBreath", IE_Pressed, this, &AOanKhienCharacterBase::StartHoldBreath);
	PlayerInputComponent->BindAction("HoldBreath", IE_Released, this, &AOanKhienCharacterBase::StopHoldBreath);

	PlayerInputComponent->BindAction("QuickSlot1", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot1);
	PlayerInputComponent->BindAction("QuickSlot2", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot2);
	PlayerInputComponent->BindAction("QuickSlot3", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot3);
	PlayerInputComponent->BindAction("QuickSlot4", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot4);
	PlayerInputComponent->BindAction("QuickSlot5", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot5);
	PlayerInputComponent->BindAction("QuickSlot6", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot6);
	PlayerInputComponent->BindAction("QuickSlot7", IE_Pressed, this, &AOanKhienCharacterBase::UseQuickSlot7);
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

void AOanKhienCharacterBase::HandleRitualEndingTriggered(EOanKhienEnding Ending)
{
	if (GetWorld())
	{
		if (AOanKhienGameMode* GM = Cast<AOanKhienGameMode>(GetWorld()->GetAuthGameMode()))
		{
			GM->RecordAndTriggerEnding(Ending);
		}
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

	if (LightMode != NewMode && FlashlightClickSFX && GetWorld())
	{
		UGameplayStatics::PlaySound2D(GetWorld(), FlashlightClickSFX, 0.65f);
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
	if (CameraFlashSFX && GetWorld())
	{
		UGameplayStatics::PlaySound2D(GetWorld(), CameraFlashSFX, 0.9f);
	}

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

bool AOanKhienCharacterBase::TryInteract()
{
	if (AActor* Target = TraceInteractable(250.0f))
	{
		IOanKhienInteractInterface::Execute_OnInteract(Target, this);
		return true;
	}
	return false;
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

	// Cập nhật Stamina (Chạy nhanh hoặc Nín thở trong tủ)
	if (bIsHoldingBreath)
	{
		Stamina = FMath::Max(0.0f, Stamina - 14.0f * DeltaTime);
		if (Stamina <= 0.0f || !bIsHiddenInCabinet)
		{
			bIsHoldingBreath = false;
		}
	}
	else if (bIsSprinting && GetVelocity().Size2D() > 10.0f)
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

	// Pin đèn giảm nhẹ khi bật và chập chờn dưới 15%; Đèn dầu dịu Oán Khí
	if (LightMode != ELightToolMode::Off)
	{
		if (LightMode == ELightToolMode::OilLamp && RuleManager && RuleManager->CurrentCurse > 0.0f)
		{
			RuleManager->ModifyCurse(-0.35f * DeltaTime);
		}

		const float DrainRate = (LightMode == ELightToolMode::UVMode) ? 1.8f : (LightMode == ELightToolMode::OilLamp ? 0.45f : 0.8f);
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

	InteractTraceAccum += DeltaTime;
	if (InteractTraceAccum >= 0.05f)
	{
		InteractTraceAccum = 0.0f;
		UpdateInteractionAndHUD();
	}
}

void AOanKhienCharacterBase::UpdateInteractionAndHUD()
{
	FocusedInteractable = bIsHiddenInCabinet ? nullptr : TraceInteractable(250.0f);

	if (!ActiveHUDWidget)
	{
		return;
	}

	if (FocusedInteractable)
	{
		const FText Prompt = IOanKhienInteractInterface::Execute_GetInteractPrompt(FocusedInteractable);
		ActiveHUDWidget->UpdateInteractPrompt(Prompt, !Prompt.IsEmpty());
	}
	else
	{
		ActiveHUDWidget->UpdateInteractPrompt(FText::GetEmpty(), false);
	}

	const float Curse01 = RuleManager ? (RuleManager->CurrentCurse / 100.0f) : 0.0f;
	ActiveHUDWidget->UpdateVitals(Stamina / 100.0f, BatteryPercent / 100.0f, Curse01);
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
	if (Speed2D < 15.0f)
	{
		const FVector RestLoc = FMath::VInterpTo(FirstPersonCamera->GetRelativeLocation(), BaseCameraRelativeLoc, DeltaTime, 10.0f);
		FirstPersonCamera->SetRelativeLocation(RestLoc);
		return;
	}

	const float BobFreq = bIsSprinting ? 13.0f : (bIsCrouched ? 5.5f : 8.5f);
	const float BobAmpZ = bIsSprinting ? 3.2f : (bIsCrouched ? 1.1f : 2.0f);
	HeadbobPhase += DeltaTime * BobFreq;

	// Kích hoạt tiếng bước chân 4 bề mặt khớp từng nhịp chân (mỗi nửa chu kỳ PI)
	const int32 StepCycle = FMath::FloorToInt(HeadbobPhase / PI);
	if (StepCycle > LastFootstepCycle)
	{
		LastFootstepCycle = StepCycle;
		if (DynamicAudio && !bIsCrouched)
		{
			DynamicAudio->PlaySurfaceFootstep();
		}
	}

	if (bDisableBob)
	{
		const FVector RestLoc = FMath::VInterpTo(FirstPersonCamera->GetRelativeLocation(), BaseCameraRelativeLoc, DeltaTime, 10.0f);
		FirstPersonCamera->SetRelativeLocation(RestLoc);
		return;
	}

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
	case 3: // Máy ghi âm EVP: Quét âm thanh siêu nhiên trong bán kính 1400cm
		if (Inventory && Inventory->HasItem(FName("ITM_EVPRecorder")) && GetWorld())
		{
			if (EVPScanSFX)
			{
				UGameplayStatics::PlaySound2D(GetWorld(), EVPScanSFX, 0.7f);
			}
			float NearestDist = 99999.0f;
			bool bDetected = false;
			for (TActorIterator<AOanKhienSnakeEntityCharacter> It(GetWorld()); It; ++It)
			{
				if (const AOanKhienSnakeEntityCharacter* Entity = *It)
				{
					const float Dist = FVector::Dist(GetActorLocation(), Entity->GetActorLocation());
					NearestDist = FMath::Min(NearestDist, Dist);
					if (Dist <= 1400.0f)
					{
						bDetected = true;
					}
				}
			}
			OnEVPPulse.Broadcast(bDetected, NearestDist);
			return true;
		}
		return false;
	case 4: // Nhang trầm (giảm 30% Oán Khí) hoặc bật/tắt Đèn dầu
		if (Inventory && RuleManager && RuleManager->CurrentCurse >= 10.0f && Inventory->RemoveItem(FName("ITM_Incense"), 1))
		{
			RuleManager->ModifyCurse(-30.0f);
			return true;
		}
		if (Inventory && Inventory->HasItem(FName("ITM_OilLamp")))
		{
			SetLightMode(LightMode == ELightToolMode::OilLamp ? ELightToolMode::Off : ELightToolMode::OilLamp);
			return true;
		}
		return false;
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

void AOanKhienCharacterBase::MoveForward(float Value)
{
	if (!bIsHiddenInCabinet && Value != 0.0f)
	{
		AddMovementInput(GetActorForwardVector(), Value);
	}
}

void AOanKhienCharacterBase::MoveRight(float Value)
{
	if (!bIsHiddenInCabinet && Value != 0.0f)
	{
		AddMovementInput(GetActorRightVector(), Value);
	}
}

void AOanKhienCharacterBase::TurnInput(float Value)
{
	if (Value == 0.0f) return;
	float Sens = 1.0f;
	if (const UGameInstance* GI = GetGameInstance())
	{
		if (const UOanKhienSettingsSubsystem* Settings = GI->GetSubsystem<UOanKhienSettingsSubsystem>())
		{
			Sens = Settings->MouseSensitivity;
		}
	}
	AddControllerYawInput(Value * Sens);
}

void AOanKhienCharacterBase::LookUpInput(float Value)
{
	if (Value == 0.0f) return;
	float Sens = 1.0f;
	bool bInvY = false;
	if (const UGameInstance* GI = GetGameInstance())
	{
		if (const UOanKhienSettingsSubsystem* Settings = GI->GetSubsystem<UOanKhienSettingsSubsystem>())
		{
			Sens = Settings->MouseSensitivity;
			bInvY = Settings->bInvertY;
		}
	}
	AddControllerPitchInput(Value * Sens * (bInvY ? -1.0f : 1.0f));
}

void AOanKhienCharacterBase::HandleInteractInput() { TryInteract(); }

void AOanKhienCharacterBase::StartSecondaryInteract()
{
	if (AActor* Target = TraceInteractable(250.0f))
	{
		ActiveSecondaryTarget = Target;
		IOanKhienInteractInterface::Execute_OnSecondaryInteract(Target, this, true);
	}
}

void AOanKhienCharacterBase::StopSecondaryInteract()
{
	if (ActiveSecondaryTarget)
	{
		IOanKhienInteractInterface::Execute_OnSecondaryInteract(ActiveSecondaryTarget, this, false);
		ActiveSecondaryTarget = nullptr;
	}
}

void AOanKhienCharacterBase::HandleSprintPressed() { SetSprinting(true); }
void AOanKhienCharacterBase::HandleSprintReleased() { SetSprinting(false); }

void AOanKhienCharacterBase::HandleCrouchToggle()
{
	if (bIsHiddenInCabinet) return;
	if (bIsCrouched) UnCrouch();
	else
	{
		SetSprinting(false);
		Crouch();
	}
}

void AOanKhienCharacterBase::HandleCameraFlashInput() { TryTriggerCameraFlash(); }
void AOanKhienCharacterBase::StartHoldBreath() { if (bIsHiddenInCabinet && Stamina > 5.0f) bIsHoldingBreath = true; }
void AOanKhienCharacterBase::StopHoldBreath() { bIsHoldingBreath = false; }

void AOanKhienCharacterBase::UseQuickSlot1() { UseQuickSlot(1); }
void AOanKhienCharacterBase::UseQuickSlot2() { UseQuickSlot(2); }
void AOanKhienCharacterBase::UseQuickSlot3() { UseQuickSlot(3); }
void AOanKhienCharacterBase::UseQuickSlot4() { UseQuickSlot(4); }
void AOanKhienCharacterBase::UseQuickSlot5() { UseQuickSlot(5); }
void AOanKhienCharacterBase::UseQuickSlot6() { UseQuickSlot(6); }
void AOanKhienCharacterBase::UseQuickSlot7() { UseQuickSlot(7); }
