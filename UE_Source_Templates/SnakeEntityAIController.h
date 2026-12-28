#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "SnakeEntityAIController.generated.h"

class UAIPerceptionComponent;
class UAISenseConfig_Sight;
class UAISenseConfig_Hearing;

UENUM(BlueprintType)
enum class EEntityAIState : uint8
{
	Patrol      UMETA(DisplayName = "Tuần tra"),
	Investigate UMETA(DisplayName = "Nghi ngờ & Kiểm tra tiếng động"),
	Chase       UMETA(DisplayName = "Truy đuổi (Chase)"),
	Stunned     UMETA(DisplayName = "Choáng / Bị đẩy lùi (Flash/Muối/Gương)")
};

/**
 * AI Controller thông minh cho Thực thể Thần Rắn / Quốc Thành:
 * - Tự bỏ qua người chơi khi đang nấp tủ & nín thở
 * - Đánh hơi trực tiếp nếu người chơi dính Dấu mùi (Luật 4)
 * - Khựng lại khi trúng Đèn Flash (2.5s), Muối (4s) hoặc Gương Bát Quái (5s)
 */
UCLASS()
class OANKHIEN_API ASnakeEntityAIController : public AAIController
{
	GENERATED_BODY()

public:
	ASnakeEntityAIController();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAIPerceptionComponent> PerceptionComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UAISenseConfig_Hearing> HearingConfig;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|AI")
	EEntityAIState CurrentState = EEntityAIState::Patrol;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|AI")
	FVector LastKnownStimulusLocation;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|AI")
	void StunEntity(float DurationSeconds);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|AI")
	void ForceChaseTarget(AActor* TargetActor);

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

private:
	FTimerHandle StunTimerHandle;
	void RecoverFromStun();
};
