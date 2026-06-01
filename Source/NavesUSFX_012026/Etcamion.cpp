// ============================================================
//  ETCamion.cpp
// ============================================================
#include "ETCamion.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AETCamion::AETCamion()
{
    VelocidadMovimiento = 450.f;
    TiempoVida = 22.f;
    NumTripulantes = 2;
    bTieneBlindaje = false;
}

void AETCamion::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(3.f, 1.5f, 1.5f));
    }
    UE_LOG(LogTemp, Log, TEXT("ETCamion [%s] → malla configurada."), *GetName());
}