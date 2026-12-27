#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RitualManagerComponent.generated.h"

UENUM(BlueprintType)
enum class ERitualStep : uint8
{
	Step0_NotStarted      UMETA(DisplayName = "Chưa bắt đầu"),
	Step1_SaltAndAsh      UMETA(DisplayName = "Bước 1: Rải Muối & Tro"),
	Step2_CandlesIncense  UMETA(DisplayName = "Bước 2: Châm Nến & Thắp Nhang"),
	Step3_MirrorTalisman  UMETA(DisplayName = "Bước 3: Gương Bát Quái & Bùa"),
	Step4_FinalJudgment   UMETA(DisplayName = "Bước 4: Chọn Kết Thúc")
};

UENUM(BlueprintType)
enum class EOanKhienEnding : uint8
{
	Ending1_SieuDo      UMETA(DisplayName = "Kết 1: Siêu Độ (True Ending)"),
	Ending2_TranYem     UMETA(DisplayName = "Kết 2: Trấn Yểm (Neutral)"),
	Ending3_BiNuotChung UMETA(DisplayName = "Kết 3: Bị Nuốt Chửng (Bad)")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRitualStepChanged, ERitualStep, NewStep);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnRitualMistake, int32, MistakeCount);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEndingTriggered, EOanKhienEnding, Ending);

/**
 * Quản lý Trận Đấu Trí Nghi Lễ Cuối Game tại Chính điện Miếu Thần Rắn.
 */
UCLASS(ClassGroup=(OanKhien), meta=(BlueprintSpawnableComponent))
class OANKHIEN_API URitualManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Ritual")
	ERitualStep CurrentStep = ERitualStep::Step0_NotStarted;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Ritual")
	int32 MistakeCount = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Ritual")
	bool bAltarCandlesLit = true;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnRitualStepChanged OnRitualStepChanged;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnRitualMistake OnRitualMistake;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnEndingTriggered OnEndingTriggered;

	/** Trả về true nếu người chơi làm đúng thứ tự bước tiếp theo */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Ritual")
	bool AttemptRitualAction(ERitualStep ActionAttempted);

	/** Quyết định kết thúc ở Bước 4 dựa trên trạng thái Evidence Board & Kỷ vật */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Ritual")
	void ResolveFinalEnding(bool bChooseConfess, bool bHasFullTruthD06, bool bHasHaiYenHairpin, float CurrentCurse);
};
