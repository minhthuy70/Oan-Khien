#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RuleManagerComponent.generated.h"

UENUM(BlueprintType)
enum class ESpiritualRule : uint8
{
	R1_RoofCrawl      UMETA(DisplayName = "Luật 1: Tiếng trườn mái tôn"),
	R2_ChalkAndBasin  UMETA(DisplayName = "Luật 2: Vạch phấn & Thau đỏ"),
	R3_ThreeKnocks    UMETA(DisplayName = "Luật 3: Gõ cửa 3 nhịp"),
	R4_ShedSnakeskin  UMETA(DisplayName = "Luật 4: Xác rắn lột"),
	R5_WhisperBehind  UMETA(DisplayName = "Luật 5: Tiếng gọi sau lưng"),
	R6_MirrorAnomaly  UMETA(DisplayName = "Luật 6: Ảnh phản chiếu lạ"),
	R7_StatueAndCandle UMETA(DisplayName = "Luật 7: Tượng đá & Nến tắt"),
	R8_NoLiesAtAltar  UMETA(DisplayName = "Luật 8: Cấm nói dối án thờ")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCurseChanged, float, NewCursePercent, float, Delta);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRuleViolated, ESpiritualRule, ViolatedRule, float, PenaltyAmount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnCurseMaxed);

/**
 * Component quản lý Chỉ số Oán Khí (0-100%) và 8 Quy tắc Tâm linh.
 * Gắn trực tiếp vào BP_FirstPersonCharacter (Minh Khang).
 */
UCLASS(ClassGroup=(OanKhien), meta=(BlueprintSpawnableComponent))
class OANKHIEN_API URuleManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	URuleManagerComponent();

	/** Oán khí hiện tại (0..100) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rules")
	float CurrentCurse = 0.0f;

	/** Dấu mùi khi dẫm xác rắn lột (Luật 4) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rules")
	bool bScentMarked = false;

	/** Đã thắp nhang bàn thờ Chương 1 để hóa giải vạch phấn (Luật 2) chưa */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Rules")
	bool bMainAltarIncenseLit = false;

	/** Danh sách các quy tắc người chơi đã đọc/mở khóa vào Sổ tay */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Rules")
	TSet<ESpiritualRule> DiscoveredRules;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnCurseChanged OnCurseChanged;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnRuleViolated OnRuleViolated;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnCurseMaxed OnCurseMaxed;

	/** Tăng hoặc giảm Oán Khí an toàn (tự kẹp 0..100 và bắn Event cho UI/VFX) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rules")
	void ModifyCurse(float Delta);

	/** Ghi nhận người chơi phạm 1 trong 8 Quy tắc */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rules")
	void TriggerRuleViolation(ESpiritualRule Rule, float PenaltyAmount);

	/** Mở khóa quy tắc vào Sổ tay (Journal UI) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rules")
	void DiscoverRule(ESpiritualRule Rule);

	/** Bắt đầu theo dõi góc quay đầu (Luật 5: Tiếng gọi sau lưng trong 6 giây) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rules")
	void StartWhisperBehindCheck(float DurationSeconds = 6.0f, float MaxAllowedTurnDeg = 110.0f);

	/** Cập nhật bộ đếm nhìn vào gương/tượng đá (Luật 6 & Luật 7) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rules")
	void UpdateHazardLookTimer(bool bIsLookingAtHazard, float DeltaTime, float ThresholdSeconds, ESpiritualRule RuleToTrigger, float Penalty);

	/** Xóa Dấu mùi bằng Tro bếp */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rules")
	void ClearScentMark();

protected:
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

private:
	bool bCheckingWhisperBehind = false;
	float WhisperCheckTimeLeft = 0.0f;
	float WhisperInitialYaw = 0.0f;
	float WhisperMaxTurnDeg = 110.0f;
	float HazardLookAccumulated = 0.0f;
	FTimerHandle ScentTimerHandle;
};
