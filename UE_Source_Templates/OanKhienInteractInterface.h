#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "OanKhienInteractInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UOanKhienInteractInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Giao diện tương tác chuẩn cho mọi đồ vật trong Oán Khiên (Cửa, Tủ nấp, Manh mối, Bàn thờ).
 * Gắn vào BP_Door, BP_HidingSpot, BP_ClueItem, BP_Altar.
 */
class OANKHIEN_API IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	/** Kích hoạt tương tác chính khi người chơi bấm E */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "OanKhien|Interaction")
	void OnInteract(AActor* Interactor);

	/** Hé nhìn / Tương tác phụ (ví dụ giữ chuột phải hé mở cửa) */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "OanKhien|Interaction")
	void OnSecondaryInteract(AActor* Interactor, bool bPressed);

	/** Trả về dòng chữ gợi ý hiện trên tâm ngắm (hỗ trợ đa ngôn ngữ) */
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "OanKhien|Interaction")
	FText GetInteractPrompt() const;
};
