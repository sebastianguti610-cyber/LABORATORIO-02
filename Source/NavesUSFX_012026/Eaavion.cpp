// ============================================================
//  EAAvion.cpp
// ============================================================
#include "EAAvion.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEAAvion::AEAAvion()
{
    AlturaVuelo = 800.f;
    VelocidadMovimiento = 1000.f;
    TiempoVida = 14.f;
    bPuedeEvadir = false; // Los aviones no se detienen a evadir
}

void AEAAvion::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Wedge_B.Shape_Wedge_B'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
    UE_LOG(LogTemp, Log, TEXT("EAAvion [%s] → malla configurada."), *GetName());
}