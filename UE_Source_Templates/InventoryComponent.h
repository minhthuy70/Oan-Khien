#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Engine/DataTable.h"
#include "InventoryComponent.generated.h"

UENUM(BlueprintType)
enum class EItemCategory : uint8
{
	Tool       UMETA(DisplayName = "Công cụ (1-3)"),
	Consumable UMETA(DisplayName = "Tiêu hao (4-7)"),
	KeyItem    UMETA(DisplayName = "Chìa khóa / Ấn"),
	Relic      UMETA(DisplayName = "Pháp khí / Kỷ vật")
};

USTRUCT(BlueprintType)
struct FItemDataRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite) FName ItemID;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText DisplayName_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText DisplayName_EN;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) EItemCategory Category = EItemCategory::Consumable;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 MaxStack = 1;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) int32 QuickSlotIndex = 0;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) float SanityImpact = 0.0f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) bool bConsumeOnUse = true;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description_VI;
	UPROPERTY(EditAnywhere, BlueprintReadWrite) FText Description_EN;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInventoryChanged, FName, ItemID, int32, NewQuantity);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBaguaMirrorCracked, int32, UsesRemaining);

/**
 * Hệ thống Túi đồ chuẩn cho Oán Khiên:
 * - Hỗ trợ ghép cặp 2 vật phẩm (Muối + Tro cho Nghi lễ)
 * - Tự động hạ cấp Gương Bát Quái sang bản Nứt sau 3 lần đẩy lùi thực thể
 */
UCLASS(ClassGroup=(OanKhien), meta=(BlueprintSpawnableComponent))
class OANKHIEN_API UInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Inventory")
	TObjectPtr<UDataTable> ItemsDataTable;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "OanKhien|Inventory")
	TMap<FName, int32> Items;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Inventory")
	int32 BaguaMirrorUsesLeft = 3;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnInventoryChanged OnInventoryChanged;

	UPROPERTY(BlueprintAssignable, Category = "OanKhien|Events")
	FOnBaguaMirrorCracked OnBaguaMirrorCracked;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inventory")
	bool AddItem(FName ItemID, int32 Amount = 1);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inventory")
	bool RemoveItem(FName ItemID, int32 Amount = 1);

	UFUNCTION(BlueprintPure, Category = "OanKhien|Inventory")
	bool HasItem(FName ItemID, int32 MinAmount = 1) const;

	/** Dùng Gương Bát Quái đẩy lùi thực thể. Trả về false nếu gương đã nứt không dùng ngoài trận được */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inventory")
	bool TryUseBaguaMirrorRepel();

	/** Kết hợp 2 món đồ trong Inventory (VD: Muối + Tro -> Gói Tẩy Uế) */
	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inventory")
	bool TryCombineItems(FName ItemA, FName ItemB, FName& OutResultItemID);
};
