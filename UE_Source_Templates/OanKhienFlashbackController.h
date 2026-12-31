#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienFlashbackController.generated.h"

class APostProcessVolume;
class ADirectionalLight;
class AExponentialHeightFog;
class UMaterialParameterCollection;

/**
 * Điều phối chuyển cảnh điện ảnh Đêm Mưa Bão <-> 12h Trưa Nắng Gắt (Flashback 1, 2, 3):
 * - Nội suy mượt PPV_FlashbackNoon BlendWeight (0 -> 1 trong 0.8s)
 * - Cập nhật MPC_OanKhien -> FlashbackBlend
 * - Tắt sương mù đêm, chỉnh ánh sáng mặt trời trưa chói chang
 */
UCLASS()
class OANKHIEN_API AOanKhienFlashbackController : public AActor
{
	GENERATED_BODY()

public:
	AOanKhienFlashbackController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Flashback")
	TObjectPtr<APostProcessVolume> FlashbackPostProcess;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Flashback")
	TObjectPtr<ADirectionalLight> SunOrMoonLight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Flashback")
	TObjectPtr<AExponentialHeightFog> NightFog;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Flashback")
	TObjectPtr<UMaterialParameterCollection> GlobalMPC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Flashback")
	float TransitionDuration = 0.85f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Flashback")
	bool bInFlashback = false;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Flashback")
	void EnterFlashbackNoon(int32 FlashbackIndex);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Flashback")
	void ExitFlashbackToNight();

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Flashback")
	void OnFlashbackStateChanged(bool bEntering, int32 FlashbackIndex);

protected:
	virtual void Tick(float DeltaTime) override;

private:
	float CurrentBlend = 0.0f;
	float TargetBlend = 0.0f;
};
