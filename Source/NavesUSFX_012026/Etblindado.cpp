// ============================================================
//  ETBlindado.cpp
// ============================================================
#include "ETBlindado.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AETBlindado::AETBlindado()
{
    VelocidadMovimiento = 380.f;
    TiempoVida = 28.f;
    NumTripulantes = 3;
    bTieneBlindaje = true;
}

void AETBlindado::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(2.5f, 2.f, 1.8f));
    }
    UE_LOG(LogTemp, Log, TEXT("ETBlindado [%s] → malla configurada."), *GetName());
}