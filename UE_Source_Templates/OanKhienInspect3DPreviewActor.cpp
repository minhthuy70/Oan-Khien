#include "OanKhienInspect3DPreviewActor.h"
#include "Components/StaticMeshComponent.h"

AOanKhienInspect3DPreviewActor::AOanKhienInspect3DPreviewActor()
{
	PrimaryActorTick.bCanEverTick = false;

	PivotRoot = CreateDefaultSubobject<USceneComponent>(TEXT("PivotRoot"));
	SetRootComponent(PivotRoot);

	PreviewMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PreviewMesh"));
	PreviewMesh->SetupAttachment(PivotRoot);
	PreviewMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PreviewMesh->SetVisibility(false);
}

void AOanKhienInspect3DPreviewActor::StartInspectMesh(UStaticMesh* MeshToInspect)
{
	if (!MeshToInspect)
	{
		return;
	}
	PreviewMesh->SetStaticMesh(MeshToInspect);
	PreviewMesh->SetRelativeRotation(FRotator::ZeroRotator);
	PreviewMesh->SetVisibility(true);
}

void AOanKhienInspect3DPreviewActor::RotateByMouseDelta(float DeltaX, float DeltaY)
{
	const FRotator DeltaRot(DeltaY * RotationSpeed * 0.02f, -DeltaX * RotationSpeed * 0.02f, 0.0f);
	PreviewMesh->AddLocalRotation(DeltaRot);
}

void AOanKhienInspect3DPreviewActor::StopInspect()
{
	PreviewMesh->SetVisibility(false);
	PreviewMesh->SetStaticMesh(nullptr);
}
