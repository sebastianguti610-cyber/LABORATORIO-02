// ============================================================
//  ETSoldado.cpp
// ============================================================
#include "ETSoldado.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AETSoldado::AETSoldado()
{
    VelocidadMovimiento = 350.f;
    TiempoVida = 20.f;
    NumTripulantes = 1;
    bTieneBlindaje = false;
}

void AETSoldado::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
    UE_LOG(LogTemp, Log, TEXT("ETSoldado [%s] → malla configurada."), *GetName());
}