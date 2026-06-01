// ============================================================
//  EADron.h  –  Enemigo Aéreo: Dron
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoAereo.h"
#include "EADron.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AEADron : public AEnemigoAereo
{
    GENERATED_BODY()

public:
    AEADron();

    /** ¿Lleva cámara de reconocimiento? */
    UPROPERTY(Category = "Dron", EditAnywhere, BlueprintReadWrite)
    bool bTieneCamara = true;

    /** Autonomía en minutos (descriptivo) */
    UPROPERTY(Category = "Dron", EditAnywhere, BlueprintReadWrite)
    float AutonomiaMinutos = 30.f;

protected:
    virtual void ConfigurarMalla() override;
};