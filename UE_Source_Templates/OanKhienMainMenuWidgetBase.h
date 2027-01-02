#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RitualManagerComponent.h"
#include "OanKhienMainMenuWidgetBase.generated.h"

class UButton;

/**
 * Lớp cha C++ cho WBP_MainMenu & Bộ sưu tập Kết thúc (Ngày 161 & 165):
 * - Tự động kiểm tra có file Save hay chưa để bật/tắt nút Continue
 * - Cung cấp hàm ghi nhận & kiểm tra 3 Kết thúc đã mở trong Gallery
 */
UCLASS(Abstract)
class OANKHIEN_API UOanKhienMainMenuWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> Btn_Continue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Menu")
	FName FirstGameplayLevelName = TEXT("Lv_Ch1_NhaCap4");

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Menu")
	void RefreshContinueAvailability();

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Menu")
	void StartNewGame(bool bClearPreviousSave = true);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Menu")
	void ContinueSavedGame();

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Gallery")
	static void RecordUnlockedEnding(EOanKhienEnding Ending);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Gallery")
	static bool IsEndingUnlocked(EOanKhienEnding Ending);
};
