#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "OanKhienSettingsSubsystem.generated.h"

/**
 * Quản lý Cài đặt Đồ họa, Âm thanh, Ngôn ngữ (VI/EN) & Accessibility (Ngày 162-164).
 */
UCLASS()
class OANKHIEN_API UOanKhienSettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Audio")
	float MasterVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Audio")
	float SFXVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Audio")
	float MusicVolume = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Audio")
	float VoiceVolume = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Controls")
	float MouseSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Controls")
	bool bInvertY = false;

	UPROPERTY(BlueprintReadWrite, Category = "OanKhien|Session")
	bool bPendingContinueFromSave = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Accessibility")
	bool bReduceHeadbob = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Accessibility")
	float SubtitleScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Settings|Language")
	FString CurrentCulture = TEXT("vi");

	/** Chuyển đổi ngôn ngữ nhanh giữa "vi" và "en" (Ngày 163) */
	UFUNCTION(BlueprintCallable, Category = "Settings|Language")
	void SetGameLanguage(const FString& CultureCode);

	/** Áp dụng cấu hình tối ưu cho RTX 4050 (FPS Limit 60/120, Quality 0..3) */
	UFUNCTION(BlueprintCallable, Category = "Settings|Graphics")
	void ApplyGraphicsPreset(int32 QualityLevel, int32 MaxFPS = 60);
};
