#include "OanKhienShedSnakeskinActor.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "OanKhienCharacterBase.h"
#include "InventoryComponent.h"
#include "RuleManagerComponent.h"
#include "TimerManager.h"

AOanKhienShedSnakeskinActor::AOanKhienShedSnakeskinActor()
{
	PrimaryActorTick.bCanEverTick = false;

	SkinMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SkinMesh"));
	SetRootComponent(SkinMesh);

	StepTrigger = CreateDefaultSubobject<UBoxComponent>(TEXT("StepTrigger"));
	StepTrigger->SetupAttachment(SkinMesh);
	StepTrigger->SetBoxExtent(FVector(90.0f, 35.0f, 45.0f));
}

void AOanKhienShedSnakeskinActor::BeginPlay()
{
	Super::BeginPlay();
	StepTrigger->OnComponentBeginOverlap.AddDynamic(this, &AOanKhienShedSnakeskinActor::OnStepOverlap);
}

void AOanKhienShedSnakeskinActor::OnStepOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bStepCooldown)
	{
		return;
	}
	if (AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(OtherActor))
	{
		if (Player->RuleManager)
		{
			bStepCooldown = true;
			Player->RuleManager->TriggerRuleViolation(ESpiritualRule::R4_ShedSnakeskin, 25.0f);
			if (UWorld* World = GetWorld())
			{
				World->GetTimerManager().SetTimer(StepCooldownHandle, this, &AOanKhienShedSnakeskinActor::ResetStepCooldown, 4.0f, false);
			}
		}
	}
}

void AOanKhienShedSnakeskinActor::OnInteract_Implementation(AActor* Interactor)
{
	AOanKhienCharacterBase* Player = Cast<AOanKhienCharacterBase>(Interactor);
	if (!Player || !Player->Inventory)
	{
		return;
	}
	if (Player->Inventory->RemoveItem(FName("ITM_Salt"), 1))
	{
		OnDissolvedBySalt();
		Destroy();
	}
}

FText AOanKhienShedSnakeskinActor::GetInteractPrompt_Implementation() const
{
	return FText::FromString(TEXT("[E] Rắc Muối hột tẩy uế xác rắn (hoặc đi vòng mép cỏ)"));
}
