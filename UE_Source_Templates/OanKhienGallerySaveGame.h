#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RitualManagerComponent.h"
#include "OanKhienGallerySaveGame.generated.h"

/**
 * Lưu vĩnh viễn danh sách các Kết thúc đã mở khóa (Ngày 165 — Endings Gallery),
 * tách biệt khỏi slot chơi hiện tại để khi chơi lại vẫn giữ nguyên bộ sưu tập.
 */
UCLASS()
class OANKHIEN_API UOanKhienGallerySaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Gallery")
	TSet<EOanKhienEnding> UnlockedEndings;
};
