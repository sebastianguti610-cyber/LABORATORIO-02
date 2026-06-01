// ============================================================
//  EALancha.h  –  Enemigo Acuático: Lancha
// ============================================================
#pragma once

#include "CoreMinimal.h"
#include "EnemigoAcuatico.h"
#include "EALancha.generated.h"

UCLASS(Blueprintable)
class NAVESUSFX_012026_API AEALancha : public AEnemigoAcuatico
{
    GENERATED_BODY()

public:
    AEALancha();

    /** ¿Es lancha de ataque rápido? */
    UPROPERTY(Category = "Lancha", EditAnywhere, BlueprintReadWrite)
    bool bEsDeAtaque = true;

    /** Potencia del motor (CV) */
    UPROPERTY(Category = "Lancha", EditAnywhere, BlueprintReadWrite)
    float PotenciaMotorCV = 300.f;

protected:
    virtual void ConfigurarMalla() override;
};