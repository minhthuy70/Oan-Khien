#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienCheckpointAltar.generated.h"

/**
 * Bàn thờ / Lư hương Checkpoint (Ngày 40):
 * - Dùng 1 bó Nhang trầm (ITM_Incense) -> Hạ -30% Oán Khí
 * - Tự động lưu toàn bộ dữ liệu vào OanKhienSaveGame
 * - Nếu bIsMainHouseAltar = true -> Mở khóa qua Vạch phấn trắng (Luật 2)
 */
UCLASS()
class OANKHIEN_API AOanKhienCheckpointAltar : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Checkpoint")
	int32 ChapterNumber = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Checkpoint")
	bool bIsMainHouseAltar = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Checkpoint")
	bool bAlreadyLit = false;

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Checkpoint")
	void OnIncenseLitVisuals();

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;
};
