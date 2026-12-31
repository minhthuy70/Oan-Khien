#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienRitualAltarActor.generated.h"

/**
 * Án thờ Nghi Lễ Cuối Game tại Chính điện Miếu Thần Rắn (Ngày 39 & 126):
 * - Mỗi lần bấm E tự động kiểm tra vật phẩm trong Inventory & thực hiện bước kế tiếp:
 *   Bước 1: Rải Muối + Tro (tạo vòng bảo vệ 15s đẩy lùi AI!)
 *   Bước 2: Châm Nến + Thắp Nhang trầm
 *   Bước 3: Chiếu Gương Bát Quái (kể cả bản Đã nứt!) + Dán Bùa cổ
 *   Bước 4: Mở lựa chọn Phán quyết (Thú nhận -> Siêu Độ | Chối bỏ -> Trấn Yểm)
 */
UCLASS()
class OANKHIEN_API AOanKhienRitualAltarActor : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Ritual")
	bool bSaltProtectionCircleActive = false;

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Ritual")
	void OnProtectionCircleVisuals(bool bActive);

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Ritual")
	void OnShowFinalJudgmentUI(bool bCanChooseAbsolution);

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;

private:
	FTimerHandle CircleTimerHandle;
	void EndProtectionCircle();
};
