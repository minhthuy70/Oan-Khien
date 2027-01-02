#include "OanKhienDocumentReaderWidgetBase.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"

void UOanKhienDocumentReaderWidgetBase::OpenDocument(UTexture2D* PageTexture, const FText& Title, const FText& CleanTranscript)
{
	bShowCleanTranscript = false;

	if (Img_DocumentTexture && PageTexture)
	{
		Img_DocumentTexture->SetBrushFromTexture(PageTexture, true);
		Img_DocumentTexture->SetVisibility(ESlateVisibility::Visible);
	}
	if (Txt_DocumentTitle)
	{
		Txt_DocumentTitle->SetText(Title);
	}
	if (Txt_CleanTranscript)
	{
		Txt_CleanTranscript->SetText(CleanTranscript);
		Txt_CleanTranscript->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UOanKhienDocumentReaderWidgetBase::ToggleCleanTranscript()
{
	bShowCleanTranscript = !bShowCleanTranscript;
	if (Txt_CleanTranscript)
	{
		Txt_CleanTranscript->SetVisibility(bShowCleanTranscript ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}
