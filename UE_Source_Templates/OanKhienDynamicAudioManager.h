#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Chaos/ChaosEngineInterface.h"
#include "OanKhienDynamicAudioManager.generated.h"

class UAudioComponent;
class USoundBase;

/**
 * Bộ quản lý Âm thanh Thích ứng (Ngày 142-150):
 * - Crossfade mượt Mưa Đêm <-> Dế Đêm Rẫy Cao Su <-> Ve Sầu Trưa Nắng Flashback
 * - Tăng âm lượng Nhịp tim & Drone kinh dị tỉ lệ thuận theo Oán Khí (0..100%)
 * - Phát tiếng bước chân đúng theo PhysicalSurface (Gạch bông, Gỗ, Đất đỏ, Vũng nước)
 * - Tự phát tiếng ván gỗ cọt kẹt ngẫu nhiên (25-45s) tăng áp lực tâm lý trong nhà tối
 */
UCLASS(ClassGroup=(OanKhien), meta=(BlueprintSpawnableComponent))
class OANKHIEN_API UOanKhienDynamicAudioManager : public UActorComponent
{
	GENERATED_BODY()

public:
	UOanKhienDynamicAudioManager();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> RainNightAmbience;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> GroveCricketsAmbience;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> CicadasNoonAmbience;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> HorrorDroneLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> HeartbeatLoop;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> RandomWoodCreakSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Footsteps")
	TObjectPtr<USoundBase> StepTileSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Footsteps")
	TObjectPtr<USoundBase> StepWoodSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Footsteps")
	TObjectPtr<USoundBase> StepRedDirtSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Footsteps")
	TObjectPtr<USoundBase> StepWaterPuddleSFX;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Audio")
	void UpdateIntensityByCurse(float CursePercent);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Audio")
	void SwitchEnvironmentAmbience(int32 EnvMode); // 0=IndoorRain, 1=OutdoorGrove, 2=FlashbackNoon

	/** Bắn tia xuống chân 120cm đọc PhysicalSurface và phát đúng tiếng bước chân */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Footsteps")
	void PlaySurfaceFootstep();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY() TObjectPtr<UAudioComponent> RainComp;
	UPROPERTY() TObjectPtr<UAudioComponent> GroveComp;
	UPROPERTY() TObjectPtr<UAudioComponent> CicadasComp;
	UPROPERTY() TObjectPtr<UAudioComponent> DroneComp;
	UPROPERTY() TObjectPtr<UAudioComponent> HeartComp;

	FTimerHandle CreakTimerHandle;
	void ScheduleNextRandomCreak();
	void TriggerRandomCreak();
};
