#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OanKhienCharacterBase.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USpotLightComponent;
class URuleManagerComponent;
class UInventoryComponent;
class UEvidenceBoardComponent;
class URitualManagerComponent;
class UOanKhienDynamicAudioManager;
class UMaterialParameterCollection;

UENUM(BlueprintType)
enum class ELightToolMode : uint8
{
	Off        UMETA(DisplayName = "Tắt đèn"),
	Flashlight UMETA(DisplayName = "Đèn pin"),
	UVMode     UMETA(DisplayName = "Đèn UV (Soi bùa/dấu vết)"),
	OilLamp    UMETA(DisplayName = "Đèn dầu (Hãm Oán Khí)")
};

/**
 * Nhân vật chính Minh Khang (FPS Horror Character):
 * - Stamina, Sprint, Crouch, Nín thở khi nấp tủ
 * - Đèn pin / Đèn UV / Flash làm choáng (hồi 25s) gắn SpringArm tạo độ trễ tay cầm tự nhiên
 * - Tích hợp sẵn 4 Manager Components của Oán Khiên
 */
UCLASS()
class OANKHIEN_API AOanKhienCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	AOanKhienCharacterBase();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UCameraComponent> FirstPersonCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpringArmComponent> LightLagArm;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USpotLightComponent> HandLight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Systems")
	TObjectPtr<URuleManagerComponent> RuleManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Systems")
	TObjectPtr<UInventoryComponent> Inventory;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Systems")
	TObjectPtr<UEvidenceBoardComponent> EvidenceBoard;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Systems")
	TObjectPtr<URitualManagerComponent> RitualManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Systems")
	TObjectPtr<UOanKhienDynamicAudioManager> DynamicAudio;

	/** Gắn MPC_OanKhien để tự bật/tắt chữ UV phát sáng khi chuyển Đèn UV (phím 2) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Light")
	TObjectPtr<UMaterialParameterCollection> GlobalMPC;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Movement")
	float WalkSpeed = 240.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Movement")
	float SprintSpeed = 460.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Movement")
	float CrouchSpeed = 140.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Stats")
	float Stamina = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Stats")
	float BatteryPercent = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Save")
	TSet<FName> UnlockedDoorIDs;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|State")
	bool bIsSprinting = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|State")
	bool bIsHiddenInCabinet = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|State")
	bool bIsHoldingBreath = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Light")
	ELightToolMode LightMode = ELightToolMode::Off;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Light")
	float FlashCooldownSeconds = 25.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "OanKhien|Light")
	float FlashCooldownRemaining = 0.0f;

	/** Đổi chế độ đèn (Off / Đèn pin / UV / Đèn dầu) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Light")
	void SetLightMode(ELightToolMode NewMode);

	/** Kích hoạt đèn Flash máy ảnh làm choáng thực thể phía trước mặt 2.5 giây */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Light")
	bool TryTriggerCameraFlash();

	/** Bắn tia tương tác 250cm từ mắt nhân vật */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Interaction")
	AActor* TraceInteractable(float ReachDistance = 250.0f) const;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Movement")
	void SetSprinting(bool bWantSprint);

	/** Sử dụng phím tắt 1..7 từ GDD_05 (1: Đèn, 2: UV, 3: EVP, 4: Nhang, 5: Muối, 6: Tro xóa dấu mùi, 7: Bùa dán cửa) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Items")
	bool UseQuickSlot(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Light")
	bool IsFlashlightOn() const { return LightMode == ELightToolMode::Flashlight || LightMode == ELightToolMode::UVMode; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

private:
	float HeadbobPhase = 0.0f;
	FVector BaseCameraRelativeLoc = FVector(0.0f, 0.0f, 64.0f);
	void UpdateProceduralHeadbob(float DeltaTime);

	UFUNCTION()
	void HandleCurseChanged(float NewCursePercent, float Delta);
};
