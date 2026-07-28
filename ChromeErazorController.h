#pragma once

#include "TTAEPluginController.h"

#include "ChromeErazorParams.h"
#include "ChromeErazorProcessor.h"


namespace chrome {


  //*****************************************************************************
  //*                          ChromeErazorController                           *
  //*                                                                           *
  //*              after effects plugin controller for ChromeErazor             *
  //*                                                                           *
  //*           does what the plug in does in a object oriented c++ form        *
  //*****************************************************************************
  class ChromeErazorController : public TTAEPluginController {

    public:

      //constructor 
      //creates parameter and processor 
      ChromeErazorController();

      virtual PF_Err ParamsChanged(PF_InData	* in_data, PF_OutData * out_data, PF_ParamDef * params[], PF_LayerDef * output);

      //this is called just before SmartRender
      virtual PF_Err RenderCalculations(PF_InData	* const in_data, PF_OutData * const out_data, PF_EffectWorld * const inputLayer, PF_SmartRenderExtra* extra);

    protected:

      // gets the buffer size we need
      virtual A_HandleSize GetProcessBufferSize(const TTAEImageInfos& imgInfos);

      // gets the buffer size we need to store sequence data
      virtual A_HandleSize GetInitialSequenceDataSize(const TTAEImageInfos& imgInfos);

      //pointer to processor 
      //theres also the base class pointer in TTAEPluginController
      //use this in this class and let TTAEPluginController use the other pointer
      ChromeErazorProcessor* Distprocessor = nullptr;
    };

}

//global instance
extern chrome::ChromeErazorController controller;

//global instance 
extern chrome::ChromeErazorProcessor processor;