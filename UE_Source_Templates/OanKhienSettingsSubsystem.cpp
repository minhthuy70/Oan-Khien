#include "OanKhienSettingsSubsystem.h"
#include "Internationalization/Culture.h"
#include "Internationalization/Internationalization.h"
#include "GameFramework/GameUserSettings.h"

void UOanKhienSettingsSubsystem::SetGameLanguage(const FString& CultureCode)
{
	CurrentCulture = CultureCode;
	FInternationalization::Get().SetCurrentLanguageAndLocale(CultureCode);
}

void UOanKhienSettingsSubsystem::ApplyGraphicsPreset(int32 QualityLevel, int32 MaxFPS)
{
	if (UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr)
	{
		const int32 Clamped = FMath::Clamp(QualityLevel, 0, 3);
		Settings->SetOverallScalabilityLevel(Clamped);
		Settings->SetFrameRateLimit(static_cast<float>(MaxFPS));
		Settings->SetVSyncEnabled(true);
		Settings->ApplySettings(false);
	}
}
