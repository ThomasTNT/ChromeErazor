#include "ChromeErazorController.h"


//*****************************************************************************
//*                          ChromeErazorController                           *
//*                                                                           *
//*              after effects plugin controller for chrome erazor            *
//*                                                                           *
//*           does what the plug in does in a object oriented c++ form        *
//*****************************************************************************

//global instance
chrome::ChromeErazorController controller;

//global instance
chrome::ChromeErazorProcessor processor;

//*********************************
// constructor 
//
// creates parameter and processor 
//*********************************
chrome::ChromeErazorController::ChromeErazorController()
                                 :Distprocessor(&processor)  
{
  Name = "ChromeErazor";
  Category = "Thomas Thiele";
  Description = "ChromaKeyer";

  //create params
  Parameters = std::make_unique<ChromeErazorParams>();

  //set processor
  TTAEPluginController::SetProcessor(Distprocessor);
}

//*********************************************************************************
// ParamsChanged
//
// this is a very important method. Here all dependent parameter changes are done
// shift as much logic as we can into the processor, but keep every AE stuff out
//*********************************************************************************
PF_Err chrome::ChromeErazorController::ParamsChanged(PF_InData	* in_data, PF_OutData * out_data, PF_ParamDef * params[], PF_LayerDef * output) {
  //TTAEPluginController::ReadParameters(params);

  /*const bool detailed = ((VintageScreenParams*)Parameters)->GetDetailed();
  const float electronic = ((VintageScreenParams*)Parameters)->GetElectronic();
  if (detailed) {
    EnableParameter(PARAM_NAME_NOISE, true, params, in_data);
    EnableParameter(PARAM_NAME_TUNING, true, params, in_data);
    EnableParameter(PARAM_NAME_SYNC, true, params, in_data);
    EnableParameter(PARAM_NAME_GHOSTLEVEL, true, params, in_data);
    EnableParameter(PARAM_NAME_ELECTRONIC, false, params, in_data);
  }
  else {
    UpdateParameter(PARAM_NAME_NOISE, electronic * 0.75f, params);
    UpdateParameter(PARAM_NAME_TUNING, electronic * 0.80f, params);
    UpdateParameter(PARAM_NAME_SYNC, electronic * 0.10f, params);
    UpdateParameter(PARAM_NAME_GHOSTLEVEL, electronic * 0.60f, params);

    EnableParameter(PARAM_NAME_NOISE, false, params, in_data);
    EnableParameter(PARAM_NAME_TUNING, false, params, in_data);
    EnableParameter(PARAM_NAME_SYNC, false, params, in_data);
    EnableParameter(PARAM_NAME_GHOSTLEVEL, false, params, in_data);
    EnableParameter(PARAM_NAME_ELECTRONIC, true, params, in_data);
  }*/

  return PF_Err_NONE;
}

//*****************************
// GetProcessBufferSize
//
// gets the buffer size we need
//*****************************
A_HandleSize chrome::ChromeErazorController::GetProcessBufferSize(const TTAEImageInfos& imgInfos) {
  return Distprocessor->GetProcessBufferSize(imgInfos.Width, imgInfos.Height);
}

//*****************************
// GetInitialSequenceDataSize
//
// gets the buffer size we need
//*****************************
A_HandleSize chrome::ChromeErazorController::GetInitialSequenceDataSize(const TTAEImageInfos& imgInfos) {
  return Distprocessor->GetInitialSequenceDataSize(imgInfos.Width, imgInfos.Height);
}

//***************************************
// RenderCalculations
//
// this is called just before SmartRender
// in SmartRender event
//***************************************
PF_Err chrome::ChromeErazorController::RenderCalculations(PF_InData	* const in_data, PF_OutData * const out_data, PF_EffectWorld * const inputLayer, PF_SmartRenderExtra* extra) {
  PF_Err err = PF_Err_NONE;
  TTAEPluginParam * const param = Parameters->GetParamById(PARAM_NAME_KEYCOLOR);
  KeySelectParam * const diagram = dynamic_cast<KeySelectParam*>(param);
  ERR(diagram->CalcChrominanceHist(in_data, out_data, inputLayer, extra));
  return err;
}
