#include "OanKhienSnakeEntityCharacter.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "SnakeEntityAIController.h"
#include "OanKhienCharacterBase.h"

AOanKhienSnakeEntityCharacter::AOanKhienSnakeEntityCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = ASnakeEntityAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	CatchSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CatchSphere"));
	CatchSphere->SetupAttachment(GetRootComponent());
	CatchSphere->SetSphereRadius(95.0f);
}

void AOanKhienSnakeEntityCharacter::BeginPlay()
{
	Super::BeginPlay();
	CatchSphere->OnComponentBeginOverlap.AddDynamic(this, &AOanKhienSnakeEntityCharacter::OnCatchOverlap);
}

void AOanKhienSnakeEntityCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (ASnakeEntityAIController* AI = Cast<ASnakeEntityAIController>(GetController()))
	{
		if (UCharacterMovementComponent* Move = GetCharacterMovement())
		{
			Move->MaxWalkSpeed = (AI->CurrentState == EEntityAIState::Chase) ? ChaseSpeed : PatrolSpeed;
		}
	}
}

void AOanKhienSnakeEntityCharacter::OnCatchOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(OtherActor);
	if (!Player || Player->bIsHiddenInCabinet)
	{
		return;
	}

	if (ASnakeEntityAIController* AI = Cast<ASnakeEntityAIController>(GetController()))
	{
		if (AI->CurrentState != EEntityAIState::Stunned)
		{
			OnPlayerCaught.Broadcast();
		}
	}
}
