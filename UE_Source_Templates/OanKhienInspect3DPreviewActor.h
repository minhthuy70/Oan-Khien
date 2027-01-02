#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OanKhienInspect3DPreviewActor.generated.h"

class UStaticMeshComponent;

/**
 * Actor hỗ trợ Soi Vật Thể 360 độ trước mắt nhân vật (Ngày 26):
 * - Ví dụ: Soi mặt sau bức ảnh C02 thấy chữ viết mờ, soi đáy lọ thuốc C10 thấy dấu vân tay
 */
UCLASS()
class OANKHIEN_API AOanKhienInspect3DPreviewActor : public AActor
{
	GENERATED_BODY()

public:
	AOanKhienInspect3DPreviewActor();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> PivotRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> PreviewMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "OanKhien|Inspect")
	float RotationSpeed = 120.0f;

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inspect")
	void StartInspectMesh(UStaticMesh* MeshToInspect);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inspect")
	void RotateByMouseDelta(float DeltaX, float DeltaY);

	UFUNCTION(BlueprintCallable, Category = "OanKhien|Inspect")
	void StopInspect();
};
