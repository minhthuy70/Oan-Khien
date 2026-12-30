#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "OanKhienPlayerController.generated.h"

/**
 * PlayerController quản lý chuyển đổi Input Mode (Chơi <-> Bảng Manh Mối / Túi đồ / Pause Menu).
 */
UCLASS()
class OANKHIEN_API AOanKhienPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|UI")
	bool bIsUIOpen = false;

	/** Bật/tắt chế độ UI (hiện con trỏ chuột & tạm dừng di chuyển khi mở Evidence Board/Inventory) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|UI")
	void SetUIOnlyMode(bool bOpenUI, UUserWidget* WidgetToFocus = nullptr, bool bPauseWorld = false);
};
