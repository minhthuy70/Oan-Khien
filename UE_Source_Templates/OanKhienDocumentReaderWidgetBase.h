#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OanKhienDocumentReaderWidgetBase.generated.h"

class UImage;
class UTextBlock;
class UTexture2D;

/**
 * Lớp cha C++ cho Giao diện Đọc Tài liệu / Nhật ký / Thư cũ (Ngày 27):
 * - Xem ảnh giấy viết tay ố cũ (T_LenhNiemPhong_C01, T_SoNo_LaoTuBua_C09...)
 * - Nút bật/tắt Chế độ Đọc Chữ Rõ (Transcript) song ngữ phòng trường hợp font viết tay khó đọc!
 */
UCLASS(Abstract)
class OANKHIEN_API UOanKhienDocumentReaderWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UImage> Img_DocumentTexture;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_DocumentTitle;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> Txt_CleanTranscript;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Document")
	bool bShowCleanTranscript = false;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Document")
	void OpenDocument(UTexture2D* PageTexture, const FText& Title, const FText& CleanTranscript);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Document")
	void ToggleCleanTranscript();
};
