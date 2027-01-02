#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienCombinationLockActor.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCombinationSolved, FName, LockSaveID);

/**
 * Hệ thống Khóa số / Khóa chữ cho Giải đố (Ngày 34):
 * - Dùng cho Ngăn bí mật tủ Hải Yến (mã "0305" lấy Kỷ vật Hải Yến)
 * - Dùng cho Tủ thuốc Lão Tư Bùa (lấy Sổ ghi nợ C09) & Rương sắt Hầm Ký Ức (lấy C13)
 */
UCLASS()
class OANKHIEN_API AOanKhienCombinationLockActor : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Puzzle")
	FName LockSaveID = TEXT("Lock_HaiYenDrawer");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Puzzle")
	FString CorrectCode = TEXT("0305");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Puzzle")
	FName RewardItemID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Puzzle")
	FName RewardClueID = NAME_None;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Puzzle")
	bool bIsSolved = false;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnCombinationSolved OnCombinationSolved;

	UFUNCTION(BlueprintImplementableEvent, Category = "OanKhien|Puzzle")
	void OnOpenKeypadUI();

	/** Gọi từ Widget Keypad UI khi người chơi bấm Xác nhận mã */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Puzzle")
	bool TrySubmitCode(const FString& EnteredCode, AActor* PlayerActor);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Puzzle")
	void RestoreSolvedState() { bIsSolved = true; }

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual FText GetInteractPrompt_Implementation() const override;
};
