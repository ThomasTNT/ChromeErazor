#include "ChromeErazorParams.h"

//*****************************************************************************
//*                           class ChromeErazorParams                          *
//*                                                                           *
//*                   container and handling class for parameters             *
//*                                                                           *
//*****************************************************************************

//*************
// constructor
//*************
chrome::ChromeErazorParams::ChromeErazorParams() {
  Logger::getInstance().println("##### CCCCC chrome::ChromeErazorParams::ChromeErazorParams");

  SetInitNumberation(2);

  AddParam(std::make_unique<KeySelectParam>("Key Color", PARAM_NAME_KEYCOLOR, KEYCOLOR_WIDTH, KEYCOLOR_HEIGHT, CHROMARES));

  AddParam(std::make_unique <TTAEPluginParamGroupStart>("General", true));
    AddParam(std::make_unique<TTAEPluginParamPopup>("Type", PARAM_NAME_KEYMODE, std::vector<std::string>{"foreground", "key only", "no keying", "ex_desat", "ex_color", "ex_blend"}, 1));
  AddParam(std::make_unique <TTAEPluginParamGroupEnd>());

  AddParam(std::make_unique <TTAEPluginParamGroupStart>("Key Signal Corrections", false));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Key Correction Background", PARAM_NAME_KEYTWEAKBACK, 0.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Key Correction Foreground", PARAM_NAME_KEYTWEAKFORE, 0.0f));
  AddParam(std::make_unique <TTAEPluginParamGroupEnd>());

  AddParam(std::make_unique <TTAEPluginParamGroupStart>("Chrome eraze", true));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Desaturation", PARAM_NAME_DESAT, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Luminance", PARAM_NAME_LUMINANCE, 0.5f));
    //AddParam(std::make_unique<TTAEPluginParamColor>("Keycolor", PARAM_NAME_COLOR_KEY, 0, 255, 0));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Color Reconstruction", PARAM_NAME_RECONSTRUCT, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamLinearFloat>("Color Desat Anti-Overcompensate", PARAM_NAME_ANTIOVERCOMP, 0.0f, 5.0f, 0.0f));
  AddParam(std::make_unique <TTAEPluginParamGroupEnd>());

  AddParam(std::make_unique <TTAEPluginParamGroupStart>("Hair enhancement", true));
    AddParam(std::make_unique<TTAEPluginParamColor>("Keycolor Hair", PARAM_NAME_COLOR_KEYHAIR, 0, 255, 0));
    AddParam(std::make_unique<TTAEPluginParamLinearFloat>("Keycolor Hair Range", PARAM_NAME_KEYHAIR_TOLER, 0.0f, 50.0f, 0.0f));
    AddParam(std::make_unique<TTAEPluginParamLinearFloat>("Keycolor Hair Slope", PARAM_NAME_KEYHAIR_RAMP, 0.0f, 50.0f, 0.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Hair Gain", PARAM_NAME_KEYHAIR_GAIN, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Hair Gain Ceiling", PARAM_NAME_KEYHAIR_CEIL, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Hair Transparency Low", PARAM_NAME_KEYHAIR_TRANL, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Hair Transparency High", PARAM_NAME_KEYHAIR_TRANS, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Hair Colorize", PARAM_NAME_KEYHAIR_CRIZE, 1.0f));
    AddParam(std::make_unique<TTAEPluginParamColor>("Hair Color", PARAM_NAME_KEYHAIR_COLOR, 0, 255, 0));
  AddParam(std::make_unique <TTAEPluginParamGroupEnd>());

  AddParam(std::make_unique <TTAEPluginParamGroupStart>("Edge Coloring", false));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Remove Color Fringe", PARAM_NAME_REMOVE, 0.0f));
    AddParam(std::make_unique<TTAEPluginParamColor>("Remove Color", PARAM_NAME_COLOR_REMOVE, 0, 255, 0));
    AddParam(std::make_unique<TTAEPluginParamPercent>("Blend Border to Color", PARAM_NAME_BLEND, 0.0f));
    AddParam(std::make_unique<TTAEPluginParamColor>("Blend Color", PARAM_NAME_COLOR_BLEND, 0, 0, 0));
  AddParam(std::make_unique <TTAEPluginParamGroupEnd>());
}

//*****************************
// copy constructor for cloning
//*****************************
chrome::ChromeErazorParams::ChromeErazorParams(const ChromeErazorParams& other) : TTAEPluginParamStruct(other) {}

//*****************
// Clone
//*****************
std::unique_ptr<TTAEPluginParamStruct> chrome::ChromeErazorParams::Clone() const {
  return std::make_unique<ChromeErazorParams>(*this);
}

//*****************
// GetKeySelect
//*****************
const chrome::KeySelectParam* chrome::ChromeErazorParams::GetKeySelect() const {
  return dynamic_cast<const KeySelectParam*>(GetParamById(PARAM_NAME_KEYCOLOR));
}



//*****************
// GetKeyMode
//*****************
chrome::KeyMode chrome::ChromeErazorParams::GetKeyMode() const {
  const unsigned int selected = GetPopupSelectionById(PARAM_NAME_KEYMODE);
  return static_cast<KeyMode>(selected > 0 ? selected - 1 : 0);
}

//*****************
// GetDesaturation
//*****************
float chrome::ChromeErazorParams::GetDesaturation() const {
  const float value = GetPercentValueById(PARAM_NAME_DESAT);
  return value;
}

//*****************
// GetLuminance
//*****************
float chrome::ChromeErazorParams::GetLuminance() const {
  const float value = GetPercentValueById(PARAM_NAME_LUMINANCE);
  return value;
}

//*********************
// GetDesatAntiOvercomp
//*********************
float chrome::ChromeErazorParams::GetDesatAntiOvercomp() const {
  const float value = GetLinearFloatValueById(PARAM_NAME_ANTIOVERCOMP);
  return value;
}

//**********************
// GetKeyTweakBackground
//**********************
float chrome::ChromeErazorParams::GetKeyTweakBackground() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYTWEAKBACK);
  return value;
}

//**********************
// GetKeyTweakForeground
//**********************
float chrome::ChromeErazorParams::GetKeyTweakForeground() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYTWEAKFORE);
  return value;
}

//*****************
// GetKeyColor
//*****************
PF_Pixel chrome::ChromeErazorParams::GetKeyColor() const {
  const PF_Pixel value = GetColorById(PARAM_NAME_COLOR_KEY);
  return value;
}

//*****************
// GetColorReconstruction
//*****************
float chrome::ChromeErazorParams::GetColorReconstruction() const {
  const float value = GetPercentValueById(PARAM_NAME_RECONSTRUCT);
  return value;
}

//*****************
// GetRemoveToColor
//*****************
float chrome::ChromeErazorParams::GetRemoveToColor() const {
  const float value = GetPercentValueById(PARAM_NAME_REMOVE);
  return value;
}

//*****************
// GetRemoveColorValue
//*****************
PF_Pixel chrome::ChromeErazorParams::GetRemoveColor() const {
  const PF_Pixel value = GetColorById(PARAM_NAME_COLOR_REMOVE);
  return value;
}

//*****************
// GetBlendToColor
//*****************
float chrome::ChromeErazorParams::GetBlendToColor() const {
  const float value = GetPercentValueById(PARAM_NAME_BLEND);
  return value;
}

//*****************
// GetBlendColor
//*****************
PF_Pixel chrome::ChromeErazorParams::GetBlendColor() const {
  const PF_Pixel value = GetColorById(PARAM_NAME_COLOR_BLEND);
  return value;
}


//*****************
// GetColorKeyHair
//*****************
PF_Pixel chrome::ChromeErazorParams::GetColorKeyHair() const {
  const PF_Pixel value = GetColorById(PARAM_NAME_COLOR_KEYHAIR);
  return value;
}

//*************************
// GetColorKeyHairTolerance
//*************************
float chrome::ChromeErazorParams::GetColorKeyHairTolerance() const {
  const float value = GetLinearFloatValueById(PARAM_NAME_KEYHAIR_TOLER);
  return value / 255.0f;
}

//*************************
// GetColorKeyHairRamp
//*************************
float chrome::ChromeErazorParams::GetColorKeyHairRamp() const {
  const float value = GetLinearFloatValueById(PARAM_NAME_KEYHAIR_RAMP);
  return value / 255.0f;
}

//*************************
// GetKeyHairGain
//*************************
float chrome::ChromeErazorParams::GetKeyHairGain() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYHAIR_GAIN);
  return value;
}

//*************************
// GetKeyHairGainCeiling
//*************************
float chrome::ChromeErazorParams::GetKeyHairGainCeiling() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYHAIR_CEIL);
  return value;
}

//**************************
// GetKeyHairTransparencyLow
//**************************
float chrome::ChromeErazorParams::GetKeyHairTransparencyLow() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYHAIR_TRANL);
  return value;
}

//***************************
// GetKeyHairTransparencyHigh
//***************************
float chrome::ChromeErazorParams::GetKeyHairTransparencyHigh() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYHAIR_TRANS);
  return value;
}

//*************************
// GetKeyHairColorize
//*************************
float chrome::ChromeErazorParams::GetKeyHairColorize() const {
  const float value = GetPercentValueById(PARAM_NAME_KEYHAIR_CRIZE);
  return value;
}

//*****************
// GetKeyHairColor
//*****************
PF_Pixel chrome::ChromeErazorParams::GetKeyHairColor() const {
  const PF_Pixel value = GetColorById(PARAM_NAME_KEYHAIR_COLOR);
  return value;
}
