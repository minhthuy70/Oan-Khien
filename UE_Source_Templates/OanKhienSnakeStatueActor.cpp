#include "OanKhienSnakeStatueActor.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Camera/CameraComponent.h"
#include "OanKhienCharacterBase.h"
#include "RuleManagerComponent.h"

AOanKhienSnakeStatueActor::AOanKhienSnakeStatueActor()
{
	PrimaryActorTick.bCanEverTick = true;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	SetRootComponent(BaseMesh);

	HeadMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("HeadMesh"));
	HeadMesh->SetupAttachment(BaseMesh);
	HeadMesh->SetRelativeLocation(FVector(0.0f, 6.0f, 170.0f));
}

void AOanKhienSnakeStatueActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (CooldownSeconds > 0.0f)
	{
		CooldownSeconds = FMath::Max(0.0f, CooldownSeconds - DeltaTime);
		return;
	}

	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (!Player || !Player->FirstPersonCamera)
	{
		return;
	}

	bool bLitByFlashlight = false;
	if (Player->IsFlashlightOn())
	{
		const FVector CamLoc = Player->FirstPersonCamera->GetComponentLocation();
		const FVector HeadLoc = HeadMesh->GetComponentLocation();
		const float Dist = FVector::Dist(CamLoc, HeadLoc);
		if (Dist <= LookBeamMaxDistance)
		{
			const FVector ToHead = (HeadLoc - CamLoc).GetSafeNormal();
			const float Dot = FVector::DotProduct(Player->FirstPersonCamera->GetForwardVector(), ToHead);
			if (Dot > 0.92f)
			{
				bLitByFlashlight = true;
			}
		}
	}

	if (bLitByFlashlight)
	{
		ExposureSeconds += DeltaTime;
		OnStatueTriggered.Broadcast(FMath::Clamp(ExposureSeconds / ViolationThresholdSeconds, 0.0f, 1.0f));
		// Đầu tượng rắn từ từ quay hướng về phía người chơi
		const FRotator TargetRot = UKismetMathLibrary::FindLookAtRotation(HeadMesh->GetComponentLocation(), Player->FirstPersonCamera->GetComponentLocation());
		const FRotator SmoothRot = FMath::RInterpTo(HeadMesh->GetComponentRotation(), TargetRot, DeltaTime, 3.0f);
		HeadMesh->SetWorldRotation(FRotator(0.0f, SmoothRot.Yaw, 0.0f));

		if (ExposureSeconds >= ViolationThresholdSeconds)
		{
			ExposureSeconds = 0.0f;
			CooldownSeconds = 12.0f;
			if (Player->RuleManager)
			{
				Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R7_StatueAndCandle, 35.0f);
			}
		}
	}
	else
	{
		ExposureSeconds = FMath::Max(0.0f, ExposureSeconds - DeltaTime * 1.5f);
	}
}
