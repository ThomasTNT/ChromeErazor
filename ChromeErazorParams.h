#pragma once

#include "TTAEPluginParametersArbitrary.h"
#include "TTAEPluginParamStruct.h"
#include "KeySelectParam.h"

namespace chrome {

//*****************************************************************************
//*                          class ChromeErazorParams                        *
//*                                                                           *
//*                   container and handling class for parameters             *
//*                                                                           *
//*****************************************************************************

enum class KeyMode {
  KEY_FOREGROUND,
  KEY_ONLY,
  NO_KEY,
  NO_KEY_DSAT_ONLY,
  NO_KEY_COLOR_RECONSTRUCT,
  NO_KEY_COLOR_BLENDING
 // KEY_BACKGROUND
};

const unsigned int KEYCOLOR_WIDTH = 512;
const unsigned int KEYCOLOR_HEIGHT = 512;
const unsigned int CHROMARES = 256;

const A_short PARAM_NAME_KEYCOLOR      = 1;

const A_short PARAM_NAME_KEYMODE       = 2;

const A_short PARAM_NAME_DESAT         = 3;
const A_short PARAM_NAME_LUMINANCE     = 4;
const A_short PARAM_NAME_KEYTWEAKBACK  = 5;
const A_short PARAM_NAME_KEYTWEAKFORE  = 6;
const A_short PARAM_NAME_COLOR_KEY     = 7;
const A_short PARAM_NAME_RECONSTRUCT   = 8;
const A_short PARAM_NAME_REMOVE        = 9;
const A_short PARAM_NAME_COLOR_REMOVE  = 10;
const A_short PARAM_NAME_BLEND         = 11;
const A_short PARAM_NAME_COLOR_BLEND   = 12;
const A_short PARAM_NAME_ANTIOVERCOMP  = 13;

const A_short PARAM_NAME_COLOR_KEYHAIR = 14;
const A_short PARAM_NAME_KEYHAIR_TOLER = 15;
const A_short PARAM_NAME_KEYHAIR_RAMP  = 16;
const A_short PARAM_NAME_KEYHAIR_GAIN  = 17;
const A_short PARAM_NAME_KEYHAIR_CEIL  = 18;
const A_short PARAM_NAME_KEYHAIR_TRANL = 19;
const A_short PARAM_NAME_KEYHAIR_TRANS = 20;
const A_short PARAM_NAME_KEYHAIR_CRIZE = 21;
const A_short PARAM_NAME_KEYHAIR_COLOR = 22;

class ChromeErazorParams : public TTAEPluginParamStruct {

  public:

    //all parameters are added here
    ChromeErazorParams();

    //copy constructor for cloning
    ChromeErazorParams(const ChromeErazorParams& other);

    //clone method 
    virtual std::unique_ptr<TTAEPluginParamStruct> Clone() const;

    //useful direct getter
    const KeySelectParam* GetKeySelect() const;

    //useful direct getter
    KeyMode GetKeyMode() const;
    float GetDesaturation() const;
    float GetLuminance() const;
    float GetDesatAntiOvercomp() const;
    float GetKeyTweakBackground() const;
    float GetKeyTweakForeground() const;
    PF_Pixel GetKeyColor() const;
    float GetColorReconstruction() const;
    float GetRemoveToColor() const;
    PF_Pixel GetRemoveColor() const;
    float GetBlendToColor() const;
    PF_Pixel GetBlendColor() const;

    PF_Pixel GetColorKeyHair() const;
    float GetColorKeyHairTolerance() const;
    float GetColorKeyHairRamp() const;
    float GetKeyHairGain() const;
    float GetKeyHairGainCeiling() const;
    float GetKeyHairTransparencyLow() const;
    float GetKeyHairTransparencyHigh() const;
    float GetKeyHairColorize() const;
    PF_Pixel GetKeyHairColor() const;


};

}
