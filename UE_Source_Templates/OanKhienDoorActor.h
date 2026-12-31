#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInteractInterface.h"
#include "OanKhienDoorActor.generated.h"

class UStaticMeshComponent;

/**
 * Cửa tương tác chuẩn cho Oán Khiên:
 * - Xoay mượt không cần Blueprint Timeline rườm rà
 * - Hỗ trợ Chìa khóa mở khóa (RequiredKeyID)
 * - Hỗ trợ Niêm phong bằng Bùa cổ trong 25 giây (bSealedByTalisman)
 * - Hỗ trợ Hé nhìn (Peek Door 22 độ khi giữ nút phụ)
 * - Hỗ trợ Sự kiện gõ cửa 3 nhịp (Luật 3): tự phạt nếu người chơi đứng gần & nhìn vào cửa!
 */
UCLASS()
class OANKHIEN_API AOanKhienDoorActor : public AActor, public IOanKhienInteractInterface
{
	GENERATED_BODY()

public:
	AOanKhienDoorActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> HingeRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Door")
	FName DoorSaveID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Door")
	bool bIsLocked = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Door")
	FName RequiredKeyID = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Door")
	float OpenAngleYaw = 92.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Door")
	float PeekAngleYaw = 22.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Door")
	bool bIsOpen = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Door")
	bool bSealedByTalisman = false;

	/** Kích hoạt sự kiện Gõ cửa 3 nhịp (Luật 3) — kiểm tra phản ứng trong 5 giây */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Rule3")
	void TriggerThreeKnocksEvent(AActor* PlayerActor);

	/** Dán Bùa cổ khóa cứng cửa trong 25 giây không cho thực thể phá vào */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Door")
	bool TryApplyTalismanSeal(AActor* Interactor);

	/** Khôi phục trạng thái cửa đã mở khóa sau khi Load SaveGame */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Door")
	void RestoreUnlockedState() { bIsLocked = false; }

	virtual void OnInteract_Implementation(AActor* Interactor) override;
	virtual void OnSecondaryInteract_Implementation(AActor* Interactor, bool bPressed) override;
	virtual FText GetInteractPrompt_Implementation() const override;

protected:
	virtual void Tick(float DeltaTime) override;

private:
	float CurrentYaw = 0.0f;
	float TargetYaw = 0.0f;
	bool bPeeking = false;
	bool bRule3WindowActive = false;
	TWeakObjectPtr<AActor> TrackedPlayer;
	FTimerHandle SealTimerHandle;
	FTimerHandle Rule3TimerHandle;

	void EndTalismanSeal();
	void EvaluateRule3();
};
