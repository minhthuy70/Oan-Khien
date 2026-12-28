#include "SnakeEntityAIController.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Hearing.h"
#include "OanKhienCharacterBase.h"
#include "RuleManagerComponent.h"
#include "TimerManager.h"

ASnakeEntityAIController::ASnakeEntityAIController()
{
	PerceptionComp = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComp"));
	SetPerceptionComponent(*PerceptionComp);

	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	SightConfig->SightRadius = 1600.0f;
	SightConfig->LoseSightRadius = 2100.0f;
	SightConfig->PeripheralVisionAngleDegrees = 60.0f;
	SightConfig->DetectionByAffiliation.bDetectEnemies = true;
	SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
	SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

	HearingConfig = CreateDefaultSubobject<UAISenseConfig_Hearing>(TEXT("HearingConfig"));
	HearingConfig->HearingRange = 1800.0f;
	HearingConfig->DetectionByAffiliation.bDetectEnemies = true;
	HearingConfig->DetectionByAffiliation.bDetectNeutrals = true;
	HearingConfig->DetectionByAffiliation.bDetectFriendlies = true;

	PerceptionComp->ConfigureSense(*SightConfig);
	PerceptionComp->ConfigureSense(*HearingConfig);
	PerceptionComp->SetDominantSense(SightConfig->GetSenseImplementation());
}

void ASnakeEntityAIController::BeginPlay()
{
	Super::BeginPlay();
	if (PerceptionComp)
	{
		PerceptionComp->OnTargetPerceptionUpdated.AddDynamic(this, &ASnakeEntityAIController::OnTargetPerceptionUpdated);
	}
}

void ASnakeEntityAIController::StunEntity(float DurationSeconds)
{
	CurrentState = EEntityAIState::Stunned;
	StopMovement();
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(StunTimerHandle, this, &ASnakeEntityAIController::RecoverFromStun, DurationSeconds, false);
	}
}

void ASnakeEntityAIController::ForceChaseTarget(AActor* TargetActor)
{
	if (CurrentState == EEntityAIState::Stunned || !TargetActor)
	{
		return;
	}
	CurrentState = EEntityAIState::Chase;
	MoveToActor(TargetActor, 75.0f);
}

void ASnakeEntityAIController::RecoverFromStun()
{
	CurrentState = EEntityAIState::Investigate;
}

void ASnakeEntityAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	if (CurrentState == EEntityAIState::Stunned)
	{
		return;
	}

	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Actor);
	if (!Player)
	{
		return;
	}

	// Nếu người chơi đang nấp trong tủ & nín thở thì AI không thấy (trừ khi dính Dấu mùi Luật 4)
	const bool bHasScent = Player->RuleManager && Player->RuleManager->bScentMarked;
	if (Player->bIsHiddenInCabinet && Player->bIsHoldingBreath && !bHasScent)
	{
		return;
	}

	if (Stimulus.WasSuccessfullySensed())
	{
		LastKnownStimulusLocation = Stimulus.StimulusLocation;
		if (Stimulus.Type == UAISense::GetSenseID<UAISense_Sight>())
		{
			CurrentState = EEntityAIState::Chase;
			MoveToActor(Player, 75.0f);
		}
		else
		{
			if (CurrentState != EEntityAIState::Chase)
			{
				CurrentState = EEntityAIState::Investigate;
				MoveToLocation(LastKnownStimulusLocation, 60.0f);
			}
		}
	}
	else if (CurrentState == EEntityAIState::Chase)
	{
		CurrentState = EEntityAIState::Investigate;
		MoveToLocation(LastKnownStimulusLocation, 60.0f);
	}
}
