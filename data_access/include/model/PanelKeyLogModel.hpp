#ifndef PANEL_KEY_LOG_MODEL_HPP
#define PANEL_KEY_LOG_MODEL_HPP

#include <string>

namespace dataAccess
{
   struct PanelKeyLogModel
   {
       int id;
       int thingId;
       std::string number;
       std::string attr;
       std::string dateTime;
   };
}

#endif