#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "EvidenceBoardComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnClueCollected, FName, ClueID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDeductionUnlocked, FName, DeductionID);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFullTruthRevealed);

/**
 * Quản lý 15 Manh mối (C01..C15) và 6 Chuỗi Suy luận nối 2 thẻ (D01..D06).
 */
UCLASS(ClassGroup=(OanKhien), meta=(BlueprintSpawnableComponent))
class OANKHIEN_API UEvidenceBoardComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Evidence")
	TSet<FName> CollectedClues;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Evidence")
	TSet<FName> UnlockedDeductions;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnClueCollected OnClueCollected;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnDeductionUnlocked OnDeductionUnlocked;

	/** Bắn ra khi giải mã xong D06 -> Kích hoạt Flashback 3 & mở khóa True Ending */
	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnFullTruthRevealed OnFullTruthRevealed;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Evidence")
	void CollectClue(FName ClueID);

	/** Thử nối 2 thẻ trên Bảng Manh Mối. Trả về ID kết luận (D01..D06) hoặc NAME_None nếu sai cặp */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Evidence")
	FName TryLinkEvidence(FName CardA, FName CardB);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Evidence")
	bool IsFullTruthSolved() const { return UnlockedDeductions.Contains(FName("D06")); }

private:
	static bool MatchPair(FName A, FName B, FName Target1, FName Target2);
};
