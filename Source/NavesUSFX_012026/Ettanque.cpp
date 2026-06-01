// ============================================================
//  ETTanque.cpp
// ============================================================
#include "ETTanque.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AETTanque::AETTanque()
{
    VelocidadMovimiento = 250.f;
    TiempoVida = 35.f;
    NumTripulantes = 4;
    bTieneBlindaje = true;
}

void AETTanque::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
        // Escalar para que el tanque sea más grande que el soldado
        MallaEnemigo->SetRelativeScale3D(FVector(2.f, 3.f, 1.5f));
    }
    UE_LOG(LogTemp, Log, TEXT("ETTanque [%s] → malla configurada."), *GetName());
}