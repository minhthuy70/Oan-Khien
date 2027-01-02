#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RitualManagerComponent.h"
#include "OanKhienCharacterBase.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USpotLightComponent;
class URuleManagerComponent;
class UInventoryComponent;
class UEvidenceBoardComponent;
class UOanKhienDynamicAudioManager;
class UMaterialParameterCollection;
class UOanKhienHUDWidgetBase;
class USoundBase;

UENUM(BlueprintType)
enum class ELightToolMode : uint8
{
	Off        UMETA(DisplayName = "Tắt đèn"),
	Flashlight UMETA(DisplayName = "Đèn pin"),
	UVMode     UMETA(DisplayName = "Đèn UV (Soi bùa/dấu vết)"),
	OilLamp    UMETA(DisplayName = "Đèn dầu (Hãm Oán Khí)")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEVPPulse, bool, bDetectedAnomaly, float, NearestDistance);

/**
 * Nhân vật chính Minh Khang (FPS Horror Character):
 * - Cài đặt sẵn toàn bộ trục di chuyển WASD, Xoay chuột (nhân độ nhạy & InvertY), E tương tác, Chuột phải hé nhìn, Shift chạy, Ctrl cúi, F Flash, Space nín thở, Phím 1..7
 * - Tự động spawn WBP_HUD (nếu gắn HUDWidgetClass), quét tâm ngắm 250cm mỗi 0.05s & đồng bộ Stamina/Pin/Oán Khí
 * - Tự động phát tiếng bước chân 4 bề mặt (Gạch/Gỗ/Đất đỏ/Vũng nước) khớp nhịp Headbob
 * - Tự động điều khiển Đèn UV & Oán Khí qua MPC_OanKhien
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

	/** Gắn MPC_OanKhien để tự bật/tắt chữ UV phát sáng & Oán Khí PostProcess */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Light")
	TObjectPtr<UMaterialParameterCollection> GlobalMPC;

	/** Gắn WBP_HUD để nhân vật tự tạo và đồng bộ thanh Pin/Stamina/Oán Khí/Tâm ngắm */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|UI")
	TSubclassOf<UOanKhienHUDWidgetBase> HUDWidgetClass;

	UPROPERTY(BlueprintReadOnly, Category = "OanKhien|UI")
	TObjectPtr<UOanKhienHUDWidgetBase> ActiveHUDWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> FlashlightClickSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> CameraFlashSFX;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Audio")
	TObjectPtr<USoundBase> EVPScanSFX;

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

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnEVPPulse OnEVPPulse;

	/** Đổi chế độ đèn (Off / Đèn pin / UV / Đèn dầu) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Light")
	void SetLightMode(ELightToolMode NewMode);

	/** Kích hoạt đèn Flash máy ảnh làm choáng thực thể phía trước mặt 2.5 giây */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Light")
	bool TryTriggerCameraFlash();

	/** Bắn tia tương tác 250cm từ mắt nhân vật */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Interaction")
	AActor* TraceInteractable(float ReachDistance = 250.0f) const;

	/** Bấm [E] tương tác với vật thể đang nhìn trúng */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Interaction")
	bool TryInteract();

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Movement")
	void SetSprinting(bool bWantSprint);

	/** Sử dụng phím tắt 1..7 từ GDD_05 (1: Đèn, 2: UV, 3: EVP, 4: Nhang/Đèn dầu, 5: Muối, 6: Tro xóa dấu mùi, 7: Bùa dán cửa) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Items")
	bool UseQuickSlot(int32 SlotIndex);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Light")
	bool IsFlashlightOn() const { return LightMode == ELightToolMode::Flashlight || LightMode == ELightToolMode::UVMode; }

protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	float HeadbobPhase = 0.0f;
	int32 LastFootstepCycle = 0;
	float InteractTraceAccum = 0.0f;
	UPROPERTY() TObjectPtr<AActor> FocusedInteractable;
	UPROPERTY() TObjectPtr<AActor> ActiveSecondaryTarget;
	FVector BaseCameraRelativeLoc = FVector(0.0f, 0.0f, 64.0f);

	void UpdateProceduralHeadbob(float DeltaTime);
	void UpdateInteractionAndHUD();

	void MoveForward(float Value);
	void MoveRight(float Value);
	void TurnInput(float Value);
	void LookUpInput(float Value);
	void HandleInteractInput();
	void StartSecondaryInteract();
	void StopSecondaryInteract();
	void HandleSprintPressed();
	void HandleSprintReleased();
	void HandleCrouchToggle();
	void HandleCameraFlashInput();
	void StartHoldBreath();
	void StopHoldBreath();
	void UseQuickSlot1();
	void UseQuickSlot2();
	void UseQuickSlot3();
	void UseQuickSlot4();
	void UseQuickSlot5();
	void UseQuickSlot6();
	void UseQuickSlot7();

	UFUNCTION()
	void HandleCurseChanged(float NewCursePercent, float Delta);

	UFUNCTION()
	void HandleRitualEndingTriggered(EOanKhienEnding Ending);
};
