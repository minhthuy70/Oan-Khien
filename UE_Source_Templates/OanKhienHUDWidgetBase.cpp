#include "OanKhienHUDWidgetBase.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"

void UOanKhienHUDWidgetBase::UpdateInteractPrompt(const FText& PromptText, bool bVisible)
{
	if (!Txt_InteractPrompt)
	{
		return;
	}
	Txt_InteractPrompt->SetText(PromptText);
	Txt_InteractPrompt->SetVisibility(bVisible ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
}

void UOanKhienHUDWidgetBase::UpdateVitals(float Stamina01, float Battery01, float Curse01)
{
	if (Bar_Stamina)
	{
		Bar_Stamina->SetPercent(FMath::Clamp(Stamina01, 0.0f, 1.0f));
		Bar_Stamina->SetVisibility(Stamina01 < 0.99f ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
	if (Bar_Battery)
	{
		Bar_Battery->SetPercent(FMath::Clamp(Battery01, 0.0f, 1.0f));
	}
	if (Img_CurseVignette)
	{
		Img_CurseVignette->SetRenderOpacity(FMath::Clamp(Curse01, 0.0f, 0.92f));
	}
}

void UOanKhienHUDWidgetBase::ShowSubtitleText(const FText& Subtitle, float Scale)
{
	if (!Txt_Subtitle)
	{
		return;
	}
	Txt_Subtitle->SetText(Subtitle);
	Txt_Subtitle->SetRenderScale(FVector2D(Scale, Scale));
	Txt_Subtitle->SetVisibility(ESlateVisibility::Visible);
}

void UOanKhienHUDWidgetBase::HideSubtitleText()
{
	if (Txt_Subtitle)
	{
		Txt_Subtitle->SetVisibility(ESlateVisibility::Collapsed);
	}
}
