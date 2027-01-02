#include "OanKhienSaltBarrierActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "OanKhienSnakeEntityCharacter.h"
#include "SnakeEntityAIController.h"

AOanKhienSaltBarrierActor::AOanKhienSaltBarrierActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SaltPileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SaltPileMesh"));
	SetRootComponent(SaltPileMesh);
	SaltPileMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	RepelTrigger = CreateDefaultSubobject<USphereComponent>(TEXT("RepelTrigger"));
	RepelTrigger->SetupAttachment(SaltPileMesh);
	RepelTrigger->SetSphereRadius(110.0f);
}

void AOanKhienSaltBarrierActor::BeginPlay()
{
	Super::BeginPlay();
	SetLifeSpan(LifeTimeSeconds);
	RepelTrigger->OnComponentBeginOverlap.AddDynamic(this, &AOanKhienSaltBarrierActor::OnBarrierOverlap);
}

void AOanKhienSaltBarrierActor::OnBarrierOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bConsumed)
	{
		return;
	}
	if (AOanKhienSnakeEntityCharacter* Entity = Cast<AOanKhienSnakeEntityCharacter>(OtherActor))
	{
		if (ASnakeEntityAIController* AI = Cast<ASnakeEntityAIController>(Entity->GetController()))
		{
			bConsumed = true;
			AI->StunEntity(StunDurationSeconds);
			OnEntityRepelled();
			SetLifeSpan(0.6f);
		}
	}
}
