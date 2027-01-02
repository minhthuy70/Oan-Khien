#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "OanKhienEvidenceBoardWidgetBase.generated.h"

class UEvidenceBoardComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnEvidencePairLinked, FName, CardA, FName, CardB, FName, UnlockedDeductionID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEvidencePairRejected, FName, CardA, FName, CardB);

/**
 * Lớp cha C++ cho WBP_EvidenceBoard (Ngày 33):
 * - Quản lý chọn thẻ 1 -> chọn thẻ 2 -> tự động kiểm tra ghép cặp với EvidenceBoardComponent
 * - Bắn Event để UI vẽ dây chỉ đỏ hoặc phát SFX_UI_Evidence_Link_Snap.wav!
 */
UCLASS(Abstract)
class OANKHIEN_API UOanKhienEvidenceBoardWidgetBase : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category = "OanKhien|EvidenceBoard")
	FName FirstSelectedCard = NAME_None;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnEvidencePairLinked OnEvidencePairLinked;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnEvidencePairRejected OnEvidencePairRejected;

	/** Click vào 1 thẻ trên bảng (lần 1 chọn thẻ nguồn, lần 2 tự thử nối dây với thẻ đích) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|EvidenceBoard")
	void HandleCardClicked(FName ClickedClueID, UEvidenceBoardComponent* BoardComponent);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|EvidenceBoard")
	void ClearSelection() { FirstSelectedCard = NAME_None; }
};
