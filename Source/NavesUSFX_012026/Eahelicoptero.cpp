// ============================================================
//  EAHelicoptero.cpp
// ============================================================
#include "EAHelicoptero.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEAHelicoptero::AEAHelicoptero()
{
    AlturaVuelo = 400.f;
    VelocidadMovimiento = 600.f;
    TiempoVida = 18.f;
}

void AEAHelicoptero::ConfigurarMalla()
{
    // En producción reemplaza por la malla real del helicóptero.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
    UE_LOG(LogTemp, Log, TEXT("EAHelicoptero [%s] → malla configurada."), *GetName());
}