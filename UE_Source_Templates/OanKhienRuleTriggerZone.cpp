#include "OanKhienRuleTriggerZone.h"
#include "Components/BoxComponent.h"
#include "OanKhienCharacterBase.h"

AOanKhienRuleTriggerZone::AOanKhienRuleTriggerZone()
{
	PrimaryActorTick.bCanEverTick = true;
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	SetRootComponent(TriggerBox);
	TriggerBox->SetBoxExtent(FVector(150.0f, 150.0f, 120.0f));
}

void AOanKhienRuleTriggerZone::BeginPlay()
{
	Super::BeginPlay();
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AOanKhienRuleTriggerZone::OnBoxBeginOverlap);
}

void AOanKhienRuleTriggerZone::OnBoxBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bTriggerOnce && bHasFired)
	{
		return;
	}

	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(OtherActor);
	if (!Player || !Player->RuleManager)
	{
		return;
	}

	bHasFired = true;
	TargetPlayer = Player;
	OnRuleCueStarted();

	switch (RuleType)
	{
	case ESpiritualRule::R1_RoofCrawl:
		bMonitoringRoofCrawl = true;
		RoofGraceRemaining = 2.0f;
		RoofMonitorRemaining = 5.0f;
		break;

	case ESpiritualRule::R2_ChalkAndBasin:
		if (!Player->RuleManager->bMainAltarIncenseLit)
		{
			Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R2_ChalkAndBasin, 30.0f);
		}
		break;

	case ESpiritualRule::R4_ShedSnakeskin:
		Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R4_ShedSnakeskin, 25.0f);
		break;

	case ESpiritualRule::R5_WhisperBehind:
		Player->RuleManager->StartWhisperBehindCheck(6.0f, 110.0f);
		break;

	default:
		break;
	}
}

void AOanKhienRuleTriggerZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!bMonitoringRoofCrawl || !TargetPlayer.IsValid() || !TargetPlayer->RuleManager)
	{
		return;
	}

	if (RoofGraceRemaining > 0.0f)
	{
		RoofGraceRemaining -= DeltaTime;
		return;
	}

	RoofMonitorRemaining -= DeltaTime;
	const bool bMovingTooFast = TargetPlayer->GetVelocity().Size2D() > 50.0f;
	if (TargetPlayer->IsFlashlightOn() || bMovingTooFast)
	{
		bMonitoringRoofCrawl = false;
		TargetPlayer->RuleManager->TriggerRuleViolation(ESpiritualRule::R1_RoofCrawl, 25.0f);
		return;
	}

	if (RoofMonitorRemaining <= 0.0f)
	{
		bMonitoringRoofCrawl = false;
	}
}
