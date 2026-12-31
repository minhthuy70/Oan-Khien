#include "OanKhienFlashbackController.h"
#include "Engine/PostProcessVolume.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Components/LightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Kismet/KismetMaterialLibrary.h"

AOanKhienFlashbackController::AOanKhienFlashbackController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AOanKhienFlashbackController::EnterFlashbackNoon(int32 FlashbackIndex)
{
	bInFlashback = true;
	TargetBlend = 1.0f;

	if (SunOrMoonLight && SunOrMoonLight->GetLightComponent())
	{
		SunOrMoonLight->SetActorRotation(FRotator(-80.0f, 35.0f, 0.0f));
		SunOrMoonLight->GetLightComponent()->SetIntensity(8.5f);
		SunOrMoonLight->GetLightComponent()->SetLightColor(FLinearColor(1.0f, 0.88f, 0.62f));
	}
	if (NightFog && NightFog->GetComponent())
	{
		NightFog->GetComponent()->SetFogDensity(0.002f);
	}
	OnFlashbackStateChanged(true, FlashbackIndex);
}

void AOanKhienFlashbackController::ExitFlashbackToNight()
{
	bInFlashback = false;
	TargetBlend = 0.0f;

	if (SunOrMoonLight && SunOrMoonLight->GetLightComponent())
	{
		SunOrMoonLight->SetActorRotation(FRotator(-35.0f, 140.0f, 0.0f));
		SunOrMoonLight->GetLightComponent()->SetIntensity(0.45f);
		SunOrMoonLight->GetLightComponent()->SetLightColor(FLinearColor(0.42f, 0.56f, 0.85f));
	}
	if (NightFog && NightFog->GetComponent())
	{
		NightFog->GetComponent()->SetFogDensity(0.035f);
	}
	OnFlashbackStateChanged(false, 0);
}

void AOanKhienFlashbackController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (!FMath::IsNearlyEqual(CurrentBlend, TargetBlend, 0.005f))
	{
		const float Speed = 1.0f / FMath::Max(0.1f, TransitionDuration);
		CurrentBlend = FMath::FInterpConstantTo(CurrentBlend, TargetBlend, DeltaTime, Speed);
		if (FlashbackPostProcess)
		{
			FlashbackPostProcess->BlendWeight = CurrentBlend;
		}
		if (GlobalMPC && GetWorld())
		{
			UKismetMaterialLibrary::SetScalarParameterValue(GetWorld(), GlobalMPC, FName("FlashbackBlend"), CurrentBlend);
		}
	}
}
