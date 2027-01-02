#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OanKhienHUDWidgetBase.generated.h"

class UTextBlock;
class UProgressBar;
class UImage;

/**
 * Lớp cha C++ cho WBP_HUD (Ngày 41 & 164):
 * - Chỉ cần đặt đúng tên Widget con trong UMG Designer (tùy chọn BindWidgetOptional nên không bao giờ crash)
 * - Tự đồng bộ Interact Prompt, Thanh Pin/Stamina, Độ mờ Vignette Oán Khí & Phụ đề song ngữ
 */
UCLASS(Abstract)
class OANKHIEN_API UOanKhienHUDWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_InteractPrompt;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_Subtitle;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_Stamina;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> Bar_Battery;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Img_CurseVignette;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|HUD")
	void UpdateInteractPrompt(const FText& PromptText, bool bVisible);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|HUD")
	void UpdateVitals(float Stamina01, float Battery01, float Curse01);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|HUD")
	void ShowSubtitleText(const FText& Subtitle, float Scale = 1.0f);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|HUD")
	void HideSubtitleText();
};
