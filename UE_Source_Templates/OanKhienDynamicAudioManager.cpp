#include "OanKhienDynamicAudioManager.h"
#include "Components/AudioComponent.h"
#include "Kismet/GameplayStatics.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "TimerManager.h"

UOanKhienDynamicAudioManager::UOanKhienDynamicAudioManager()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UOanKhienDynamicAudioManager::BeginPlay()
{
	Super::BeginPlay();
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	auto SpawnLoop = [Owner](USoundBase* Sound, float InitVol) -> UAudioComponent*
	{
		if (!Sound) return nullptr;
		UAudioComponent* Comp = UGameplayStatics::SpawnSoundAttached(Sound, Owner->GetRootComponent());
		if (Comp)
		{
			Comp->SetVolumeMultiplier(InitVol);
		}
		return Comp;
	};

	RainComp = SpawnLoop(RainNightAmbience, 0.7f);
	GroveComp = SpawnLoop(GroveCricketsAmbience, 0.0f);
	CicadasComp = SpawnLoop(CicadasNoonAmbience, 0.0f);
	DroneComp = SpawnLoop(HorrorDroneLoop, 0.05f);
	HeartComp = SpawnLoop(HeartbeatLoop, 0.0f);

	ScheduleNextRandomCreak();
}

void UOanKhienDynamicAudioManager::UpdateIntensityByCurse(float CursePercent)
{
	const float Alpha = FMath::Clamp(CursePercent / 100.0f, 0.0f, 1.0f);
	if (DroneComp)
	{
		DroneComp->SetVolumeMultiplier(FMath::Lerp(0.05f, 0.85f, Alpha));
	}
	if (HeartComp)
	{
		const float HeartVol = (CursePercent >= 40.0f) ? FMath::Lerp(0.15f, 0.95f, (CursePercent - 40.0f) / 60.0f) : 0.0f;
		HeartComp->SetVolumeMultiplier(HeartVol);
		HeartComp->SetPitchMultiplier(FMath::Lerp(1.0f, 1.45f, Alpha));
	}
}

void UOanKhienDynamicAudioManager::SwitchEnvironmentAmbience(int32 EnvMode)
{
	if (RainComp) RainComp->AdjustVolume(1.2f, EnvMode == 0 ? 0.75f : (EnvMode == 1 ? 0.35f : 0.0f));
	if (GroveComp) GroveComp->AdjustVolume(1.2f, EnvMode == 1 ? 0.65f : 0.0f);
	if (CicadasComp) CicadasComp->AdjustVolume(0.8f, EnvMode == 2 ? 0.70f : 0.0f);
}

void UOanKhienDynamicAudioManager::PlaySurfaceFootstep()
{
	AActor* Owner = GetOwner();
	if (!Owner || !GetWorld())
	{
		return;
	}

	const FVector Start = Owner->GetActorLocation();
	const FVector End = Start - FVector(0.0f, 0.0f, 125.0f);
	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(Owner);
	Params.bReturnPhysicalMaterial = true;

	USoundBase* ChosenStep = StepTileSFX;
	if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params) && Hit.PhysMaterial.IsValid())
	{
		switch (Hit.PhysMaterial->SurfaceType)
		{
		case SurfaceType1: ChosenStep = StepTileSFX; break;
		case SurfaceType2: ChosenStep = StepWoodSFX; break;
		case SurfaceType3: ChosenStep = StepRedDirtSFX; break;
		case SurfaceType4: ChosenStep = StepWaterPuddleSFX; break;
		default: break;
		}
	}

	if (ChosenStep)
	{
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), ChosenStep, Start, 0.85f, FMath::FRandRange(0.92f, 1.08f));
	}
}

void UOanKhienDynamicAudioManager::ScheduleNextRandomCreak()
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(CreakTimerHandle, this, &UOanKhienDynamicAudioManager::TriggerRandomCreak, FMath::FRandRange(24.0f, 44.0f), false);
	}
}

void UOanKhienDynamicAudioManager::TriggerRandomCreak()
{
	AActor* Owner = GetOwner();
	if (Owner && RandomWoodCreakSFX && GetWorld())
	{
		const FVector RandomOffset = FVector(FMath::FRandRange(-450.0f, 450.0f), FMath::FRandRange(-450.0f, 450.0f), 180.0f);
		UGameplayStatics::PlaySoundAtLocation(GetWorld(), RandomWoodCreakSFX, Owner->GetActorLocation() + RandomOffset, 0.55f);
	}
	ScheduleNextRandomCreak();
}
