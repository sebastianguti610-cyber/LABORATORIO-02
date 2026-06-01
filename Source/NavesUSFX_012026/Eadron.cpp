// ============================================================
//  EADron.cpp
// ============================================================
#include "EADron.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEADron::AEADron()
{
    AlturaVuelo = 250.f;
    VelocidadMovimiento = 500.f;
    TiempoVida = 12.f;
    bPuedeEvadir = true;
}

void AEADron::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Torus.Shape_Torus'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
    UE_LOG(LogTemp, Log, TEXT("EADron [%s] → malla configurada."), *GetName());
}