#include "RuleManagerComponent.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"

URuleManagerComponent::URuleManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void URuleManagerComponent::ModifyCurse(float Delta)
{
	const float OldCurse = CurrentCurse;
	CurrentCurse = FMath::Clamp(CurrentCurse + Delta, 0.0f, 100.0f);
	if (!FMath::IsNearlyEqual(OldCurse, CurrentCurse))
	{
		OnCurseChanged.Broadcast(CurrentCurse, CurrentCurse - OldCurse);
	}
	if (CurrentCurse >= 100.0f)
	{
		OnCurseMaxed.Broadcast();
	}
}

void URuleManagerComponent::TriggerRuleViolation(ESpiritualRule Rule, float PenaltyAmount)
{
	if (Rule == ESpiritualRule::R4_ShedSnakeskin)
	{
		bScentMarked = true;
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(ScentTimerHandle, this, &URuleManagerComponent::ClearScentMark, 45.0f, false);
		}
	}
	OnRuleViolated.Broadcast(Rule, PenaltyAmount);
	ModifyCurse(PenaltyAmount);
}

void URuleManagerComponent::DiscoverRule(ESpiritualRule Rule)
{
	DiscoveredRules.Add(Rule);
}

void URuleManagerComponent::StartWhisperBehindCheck(float DurationSeconds, float MaxAllowedTurnDeg)
{
	if (AActor* Owner = GetOwner())
	{
		bCheckingWhisperBehind = true;
		WhisperCheckTimeLeft = DurationSeconds;
		WhisperInitialYaw = Owner->GetActorRotation().Yaw;
		WhisperMaxTurnDeg = MaxAllowedTurnDeg;
	}
}

void URuleManagerComponent::UpdateHazardLookTimer(bool bIsLookingAtHazard, float DeltaTime, float ThresholdSeconds, ESpiritualRule RuleToTrigger, float Penalty)
{
	if (!bIsLookingAtHazard)
	{
		HazardLookAccumulated = FMath::Max(0.0f, HazardLookAccumulated - DeltaTime * 1.5f);
		return;
	}

	HazardLookAccumulated += DeltaTime;
	if (HazardLookAccumulated >= ThresholdSeconds)
	{
		HazardLookAccumulated = 0.0f;
		TriggerRuleViolation(RuleToTrigger, Penalty);
	}
}

void URuleManagerComponent::ClearScentMark()
{
	bScentMarked = false;
}

void URuleManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (bCheckingWhisperBehind)
	{
		WhisperCheckTimeLeft -= DeltaTime;
		if (AActor* Owner = GetOwner())
		{
			const float CurrentYaw = Owner->GetActorRotation().Yaw;
			const float DeltaYaw = FMath::Abs(FMath::FindDeltaAngleDegrees(WhisperInitialYaw, CurrentYaw));
			if (DeltaYaw >= WhisperMaxTurnDeg)
			{
				bCheckingWhisperBehind = false;
				TriggerRuleViolation(ESpiritualRule::R5_WhisperBehind, 35.0f);
				return;
			}
		}
		if (WhisperCheckTimeLeft <= 0.0f)
		{
			bCheckingWhisperBehind = false;
		}
	}
}
