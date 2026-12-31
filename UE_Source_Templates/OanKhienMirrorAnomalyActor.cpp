#include "OanKhienMirrorAnomalyActor.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/CameraComponent.h"
#include "OanKhienCharacterBase.h"
#include "RuleManagerComponent.h"

AOanKhienMirrorAnomalyActor::AOanKhienMirrorAnomalyActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AOanKhienMirrorAnomalyActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!bAnomalyActive)
	{
		return;
	}
	if (CooldownLeft > 0.0f)
	{
		CooldownLeft = FMath::Max(0.0f, CooldownLeft - DeltaTime);
		return;
	}

	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (!Player || !Player->FirstPersonCamera || !Player->RuleManager)
	{
		return;
	}

	const FVector CamLoc = Player->FirstPersonCamera->GetComponentLocation();
	const float Dist = FVector::Dist(CamLoc, GetActorLocation());
	const FVector ToMirror = (GetActorLocation() - CamLoc).GetSafeNormal();
	const float Dot = FVector::DotProduct(Player->FirstPersonCamera->GetForwardVector(), ToMirror);

	const bool bIsLooking = (Dist <= MaxDistance && Dot > 0.85f);
	const float PrevCurse = Player->RuleManager->CurrentCurse;
	Player->RuleManager->UpdateHazardLookTimer(bIsLooking, DeltaTime, ViolationTimeSeconds, ESpiritualRule::R6_MirrorAnomaly, 30.0f);

	if (Player->RuleManager->CurrentCurse > PrevCurse)
	{
		Player->Stamina = 0.0f;
		CooldownLeft = 10.0f;
	}
}
