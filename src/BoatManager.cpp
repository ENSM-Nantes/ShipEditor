#include "BoatManager.hpp"
#include "BoatRow.hpp"
#include "empirical_ship.h"
#include <gtkmm.h>
#include <fstream>
#include <filesystem>
#include <json/json.h>

namespace fs = std::filesystem;

void BoatManager::ParseMesh(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.mesh.fileName = aJsonRoot["mesh"]["name"].asString();
  aBoat.mesh.makeTransparent = aJsonRoot["mesh"]["makeTransparent"].asBool();    
  aBoat.mesh.scaleFactor = aJsonRoot["mesh"]["scaleFactor"].asFloat();
  aBoat.mesh.yCorrection = aJsonRoot["mesh"]["yCorrection"].asFloat();
  aBoat.mesh.angleCorrection = aJsonRoot["mesh"]["angleCorrection"].asInt();
  aBoat.mesh.nbrViews = aJsonRoot["mesh"]["numberOfViews"].asInt();

  aBoat.mesh.viewList.views.resize(aBoat.mesh.nbrViews);
    
  for (unsigned char i=0; i<aBoat.mesh.nbrViews; i++)
    {
      aBoat.mesh.viewList.views[i].vector[0] = aJsonRoot["mesh"]["views"][i][0].asFloat();
      aBoat.mesh.viewList.views[i].vector[1] = aJsonRoot["mesh"]["views"][i][1].asFloat();
      aBoat.mesh.viewList.views[i].vector[2] = aJsonRoot["mesh"]["views"][i][2].asFloat();
      aBoat.mesh.viewList.views[i].isTop = aJsonRoot["mesh"]["views"][i][3].asBool();
    }
}

void BoatManager::SetMesh(Boat& aBoat, Json::Value& aJsonRoot)
{
  if (aBoat.mesh.nbrViews < 0) aBoat.mesh.nbrViews = 0;
  aBoat.mesh.viewList.views.resize(aBoat.mesh.nbrViews);

  aJsonRoot["mesh"]["name"] = aBoat.mesh.fileName;
  aJsonRoot["mesh"]["makeTransparent"] = aBoat.mesh.makeTransparent;
  aJsonRoot["mesh"]["scaleFactor"] = aBoat.mesh.scaleFactor;
  aJsonRoot["mesh"]["yCorrection"] = aBoat.mesh.yCorrection;
  aJsonRoot["mesh"]["angleCorrection"] = aBoat.mesh.angleCorrection;
  aJsonRoot["mesh"]["numberOfViews"] = aBoat.mesh.nbrViews;

  for(unsigned char i=0; i<aBoat.mesh.nbrViews; i++)
    {
      aJsonRoot["mesh"]["views"][i][0] = aBoat.mesh.viewList.views[i].vector[0];
      aJsonRoot["mesh"]["views"][i][1] = aBoat.mesh.viewList.views[i].vector[1];
      aJsonRoot["mesh"]["views"][i][2] = aBoat.mesh.viewList.views[i].vector[2];
      aJsonRoot["mesh"]["views"][i][3] = aBoat.mesh.viewList.views[i].isTop;
    }
}

void BoatManager::ParseGeneral(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.displayName = aJsonRoot["general"]["boatName"].asString();
  aBoat.imgName = aJsonRoot["general"]["imgName"].asString();
  aBoat.typeStr = aJsonRoot["general"]["typeStr"].asString();  aBoat.desc = aJsonRoot["general"]["desc"].asString();
  aBoat.dest = aJsonRoot["general"]["dest"].asString();
  aBoat.type = aJsonRoot["general"]["type"].asInt();
  aBoat.mmsi = aJsonRoot["general"]["mmsi"].asInt();
  aBoat.imo = aJsonRoot["general"]["imo"].asInt();
  aBoat.callSign = aJsonRoot["general"]["callSign"].asString();
  aBoat.credits = aJsonRoot["general"]["credits"].asString();
}

void BoatManager::SetGeneral(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["general"]["boatName"] = aBoat.displayName;
  aJsonRoot["general"]["imgName"] = aBoat.imgName;
  aJsonRoot["general"]["typeStr"] = aBoat.typeStr;
  aJsonRoot["general"]["desc"] = aBoat.desc;
  aJsonRoot["general"]["dest"] = aBoat.dest;
  aJsonRoot["general"]["type"] = aBoat.type;
  aJsonRoot["general"]["mmsi"] = aBoat.mmsi;
  aJsonRoot["general"]["imo"] = aBoat.imo;
  aJsonRoot["general"]["callSign"] = aBoat.callSign;
  aJsonRoot["general"]["credits"] = aBoat.credits;
}

void BoatManager::ParseDepth(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.hasDepthSounder = aJsonRoot["depthSounder"]["number"].asBool();
  aBoat.maxDepth = aJsonRoot["depthSounder"]["maxDepth"].asFloat();
}

void BoatManager::SetDepth(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["depthSounder"]["number"] = aBoat.hasDepthSounder;
  aJsonRoot["depthSounder"]["maxDepth"] = aBoat.maxDepth;
}

void BoatManager::SetAddedMass(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["addedMass"]["pX"] = aBoat.addedMass.mpX;
  aJsonRoot["addedMass"]["pY"] = aBoat.addedMass.mpY;
  aJsonRoot["addedMass"]["pZ"] = aBoat.addedMass.jpZ;
}

void BoatManager::ParseRadar(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.hasRadar = aJsonRoot["radar"]["number"].asBool();
  aBoat.radarScreen.vector[0] = aJsonRoot["radar"]["pos"][0].asFloat();
  aBoat.radarScreen.vector[1] = aJsonRoot["radar"]["pos"][1].asFloat();
  aBoat.radarScreen.vector[2] = aJsonRoot["radar"]["pos"][2].asFloat();
  aBoat.radarScreen.size = aJsonRoot["radar"]["size"].asFloat();
  aBoat.radarScreen.tilt = aJsonRoot["radar"]["tilt"].asFloat();
}

void BoatManager::SetRadar(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["radar"]["number"] = aBoat.hasRadar == true ? 1 : 0;
  aJsonRoot["radar"]["pos"][0] = aBoat.radarScreen.vector[0];
  aJsonRoot["radar"]["pos"][1] = aBoat.radarScreen.vector[1];
  aJsonRoot["radar"]["pos"][2] = aBoat.radarScreen.vector[2];
  aJsonRoot["radar"]["size"] = aBoat.radarScreen.size;
  aJsonRoot["radar"]["tilt"] = aBoat.radarScreen.tilt;
}

void BoatManager::ParsePhysical(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.rho = aJsonRoot["geoParams"]["rho"].asFloat();
  aBoat.physicalCharac.lPP = aJsonRoot["geoParams"]["length"].asFloat();
  aBoat.physicalCharac.b = aJsonRoot["geoParams"]["breadth"].asFloat();
  aBoat.physicalCharac.d = aJsonRoot["geoParams"]["draugth"].asFloat();
  aBoat.physicalCharac.volume = aJsonRoot["geoParams"]["subwaterVolume"].asFloat();
  aBoat.physicalCharac.xG = aJsonRoot["geoParams"]["longGravityCenter"].asFloat();
  aBoat.physicalCharac.zG = aJsonRoot["geoParams"]["altGravityCenter"].asFloat();
  aBoat.physicalCharac.gM = aJsonRoot["geoParams"]["GM"].asFloat();
  aBoat.physicalCharac.kM = aJsonRoot["geoParams"]["KM"].asFloat();
  aBoat.physicalCharac.cB = aJsonRoot["geoParams"]["blockCoef"].asFloat();
  aBoat.physicalCharac.h = aJsonRoot["geoParams"]["airHeight"].asFloat();
  aBoat.physicalCharac.coefH = aJsonRoot["geoParams"]["airDraftCoefH"].asFloat();
  aBoat.physicalCharac.coefL = aJsonRoot["geoParams"]["airDraftCoefL"].asFloat();
}

void BoatManager::SetPhysical(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["geoParams"]["rho"] = aBoat.rho;
  aJsonRoot["geoParams"]["length"] = aBoat.physicalCharac.lPP;
  aJsonRoot["geoParams"]["breadth"] = aBoat.physicalCharac.b;
  aJsonRoot["geoParams"]["draugth"] = aBoat.physicalCharac.d;
  aJsonRoot["geoParams"]["subwaterVolume"] = aBoat.physicalCharac.volume;
  aJsonRoot["geoParams"]["longGravityCenter"] = aBoat.physicalCharac.xG;
  aJsonRoot["geoParams"]["altGravityCenter"] = aBoat.physicalCharac.zG;
  aJsonRoot["geoParams"]["GM"] = aBoat.physicalCharac.gM;
  aJsonRoot["geoParams"]["KM"] = aBoat.physicalCharac.kM;
  aJsonRoot["geoParams"]["blockCoef"] = aBoat.physicalCharac.cB;
  aJsonRoot["geoParams"]["airHeight"] = aBoat.physicalCharac.h;
  aJsonRoot["geoParams"]["airDraftCoefH"] = aBoat.physicalCharac.coefH;
  aJsonRoot["geoParams"]["airDraftCoefL"] = aBoat.physicalCharac.coefL;
}

void BoatManager::ParseRudder(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.rudder.number = aJsonRoot["rudder"]["number"].asInt();
  aBoat.rudder.spacing = aJsonRoot["rudder"]["spacing"].asFloat();
  aBoat.rudder.hR = aJsonRoot["rudder"]["spanLength"].asFloat();
  aBoat.rudder.aR = aJsonRoot["rudder"]["areaMobPart"].asFloat();                  
  aBoat.rudder.lambdaR = aJsonRoot["rudder"]["aspectRatio"].asFloat();            
  aBoat.rudder.rrMax = aJsonRoot["rudder"]["maxSpeed"].asFloat();
  aBoat.rudder.deltaMax = aJsonRoot["rudder"]["maxAngle"].asFloat();
}

void BoatManager::ParseHull(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.hull.invertRoll = aJsonRoot["hull"]["invertRoll"].asBool();
  aBoat.hull.linearExtCoeff = aJsonRoot["hull"]["linearExtCoeff"].asFloat();
  aBoat.hull.xp0 = aJsonRoot["hull"]["xp0"].asFloat();
  aBoat.hull.xpVV = aJsonRoot["hull"]["xpVV"].asFloat();
  aBoat.hull.xpVR = aJsonRoot["hull"]["xpVR"].asFloat();
  aBoat.hull.xpRR = aJsonRoot["hull"]["xpRR"].asFloat();
  aBoat.hull.xpVVVV = aJsonRoot["hull"]["xpVVVV"].asFloat();
  aBoat.hull.ypV = aJsonRoot["hull"]["ypV"].asFloat();
  aBoat.hull.ypR = aJsonRoot["hull"]["ypR"].asFloat();
  aBoat.hull.ypVVV = aJsonRoot["hull"]["ypVVV"].asFloat();
  aBoat.hull.ypVVR = aJsonRoot["hull"]["ypVVR"].asFloat();
  aBoat.hull.ypVRR = aJsonRoot["hull"]["ypVRR"].asFloat();
  aBoat.hull.ypRRR = aJsonRoot["hull"]["ypRRR"].asFloat();
  aBoat.hull.npV = aJsonRoot["hull"]["npV"].asFloat();
  aBoat.hull.npR = aJsonRoot["hull"]["npR"].asFloat();
  aBoat.hull.npVVV = aJsonRoot["hull"]["npVVV"].asFloat();
  aBoat.hull.npVVR = aJsonRoot["hull"]["npVVR"].asFloat();
  aBoat.hull.npVRR = aJsonRoot["hull"]["npVRR"].asFloat();
  aBoat.hull.npRRR = aJsonRoot["hull"]["npRRR"].asFloat();
  aBoat.hull.kpG = aJsonRoot["hull"]["kpG"].asFloat();
  aBoat.hull.kpB = aJsonRoot["hull"]["kpB"].asFloat();
  aBoat.hull.kpR = aJsonRoot["hull"]["kpR"].asFloat();
  aBoat.hull.kpBBG = aJsonRoot["hull"]["kpBBG"].asFloat();
  aBoat.hull.kpBRG = aJsonRoot["hull"]["kpBRG"].asFloat();
  aBoat.hull.kpRRG = aJsonRoot["hull"]["kpRRG"].asFloat();
  aBoat.hull.kpBBB = aJsonRoot["hull"]["kpBBB"].asFloat();
  aBoat.hull.kpBBR = aJsonRoot["hull"]["kpBBR"].asFloat();
  aBoat.hull.kpBRR = aJsonRoot["hull"]["kpBRR"].asFloat();
  aBoat.hull.kpRRR = aJsonRoot["hull"]["kpRRR"].asFloat();
}

void BoatManager::SetHull(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["hull"]["invertRoll"] = aBoat.hull.invertRoll;
  aJsonRoot["hull"]["linearExtCoeff"] = aBoat.hull.linearExtCoeff;
  aJsonRoot["hull"]["xp0"] = aBoat.hull.xp0;
  aJsonRoot["hull"]["xpVV"] = aBoat.hull.xpVV;
  aJsonRoot["hull"]["xpVR"] = aBoat.hull.xpVR;
  aJsonRoot["hull"]["xpRR"] = aBoat.hull.xpRR;
  aJsonRoot["hull"]["xpVVVV"] = aBoat.hull.xpVVVV;
  aJsonRoot["hull"]["ypV"] = aBoat.hull.ypV;
  aJsonRoot["hull"]["ypR"] = aBoat.hull.ypR;
  aJsonRoot["hull"]["ypVVV"] = aBoat.hull.ypVVV;
  aJsonRoot["hull"]["ypVVR"] = aBoat.hull.ypVVR;
  aJsonRoot["hull"]["ypVRR"] = aBoat.hull.ypVRR;
  aJsonRoot["hull"]["ypRRR"] = aBoat.hull.ypRRR;
  aJsonRoot["hull"]["npV"] = aBoat.hull.npV;
  aJsonRoot["hull"]["npR"] = aBoat.hull.npR;
  aJsonRoot["hull"]["npVVV"] = aBoat.hull.npVVV;
  aJsonRoot["hull"]["npVVR"] = aBoat.hull.npVVR;
  aJsonRoot["hull"]["npVRR"] = aBoat.hull.npVRR;
  aJsonRoot["hull"]["npRRR"] = aBoat.hull.npRRR;
  aJsonRoot["hull"]["kpG"] = aBoat.hull.kpG;
  aJsonRoot["hull"]["kpB"] = aBoat.hull.kpB;
  aJsonRoot["hull"]["kpR"] = aBoat.hull.kpR;
  aJsonRoot["hull"]["kpBBG"] = aBoat.hull.kpBBG;
  aJsonRoot["hull"]["kpBRG"] = aBoat.hull.kpBRG;
  aJsonRoot["hull"]["kpRRG"] = aBoat.hull.kpRRG;
  aJsonRoot["hull"]["kpBBB"] = aBoat.hull.kpBBB;
  aJsonRoot["hull"]["kpBBR"] = aBoat.hull.kpBBR;
  aJsonRoot["hull"]["kpBRR"] = aBoat.hull.kpBRR;
  aJsonRoot["hull"]["kpRRR"] = aBoat.hull.kpRRR;
}

void BoatManager::SetLight(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["lights"]["numberOfLights"] = aBoat.light.number;

  for(unsigned char i=0; i<5; i++)
    {
      aJsonRoot["lights"]["list"][i]["x"] = aBoat.light.light[i].data[0];
      aJsonRoot["lights"]["list"][i]["y"] = aBoat.light.light[i].data[1];
      aJsonRoot["lights"]["list"][i]["z"] = aBoat.light.light[i].data[2];
      aJsonRoot["lights"]["list"][i]["range"] = aBoat.light.light[i].data[3];
      aJsonRoot["lights"]["list"][i]["red"] = aBoat.light.light[i].data[4];
      aJsonRoot["lights"]["list"][i]["green"] = aBoat.light.light[i].data[5];
      aJsonRoot["lights"]["list"][i]["blue"] = aBoat.light.light[i].data[6];
      aJsonRoot["lights"]["list"][i]["startAngle"] = aBoat.light.light[i].data[7];
      aJsonRoot["lights"]["list"][i]["endAngle"] = aBoat.light.light[i].data[8];
    }
}

void BoatManager::ParseLight(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.light.number = aJsonRoot["lights"]["numberOfLights"].asInt();
    
  for (unsigned char i=0; i<5; i++)
    {
      aBoat.light.light[i].data[0] = aJsonRoot["lights"]["list"][i]["x"].asFloat();
      aBoat.light.light[i].data[1] = aJsonRoot["lights"]["list"][i]["y"].asFloat();
      aBoat.light.light[i].data[2] = aJsonRoot["lights"]["list"][i]["z"].asFloat();      
      aBoat.light.light[i].data[3] = aJsonRoot["lights"]["list"][i]["range"].asFloat();
      aBoat.light.light[i].data[4] = aJsonRoot["lights"]["list"][i]["red"].asFloat();
      aBoat.light.light[i].data[5] = aJsonRoot["lights"]["list"][i]["green"].asFloat();
      aBoat.light.light[i].data[6] = aJsonRoot["lights"]["list"][i]["blue"].asFloat();
      aBoat.light.light[i].data[7] = aJsonRoot["lights"]["list"][i]["startAngle"].asFloat();
      aBoat.light.light[i].data[8] = aJsonRoot["lights"]["list"][i]["endAngle"].asFloat();
    }
}

void BoatManager::SetRudder(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["rudder"]["number"] = aBoat.rudder.number;
  aJsonRoot["rudder"]["spacing"] = aBoat.rudder.spacing;
  aJsonRoot["rudder"]["spanLength"] = aBoat.rudder.hR;
  aJsonRoot["rudder"]["areaMobPart"] = aBoat.rudder.aR;
  aJsonRoot["rudder"]["longCoordinateRatio"] = aBoat.rudder.xPr;
  aJsonRoot["rudder"]["forceIncreaseFactor"] = aBoat.rudder.aH;
  aJsonRoot["rudder"]["steeringResistanceFactor"] = aBoat.rudder.tR;
  aJsonRoot["rudder"]["longLateralForce"] = aBoat.rudder.xPh;
  aJsonRoot["rudder"]["wakeFractionRatio"] = aBoat.rudder.epsilon;
  aJsonRoot["rudder"]["expConstUr"] = aBoat.rudder.kappa;
  aJsonRoot["rudder"]["longCoordinatePos"] = aBoat.rudder.lPr;
  aJsonRoot["rudder"]["aspectRatio"] = aBoat.rudder.lambdaR;
  aJsonRoot["rudder"]["flowCoef"][0] = aBoat.rudder.gammaR[0];
  aJsonRoot["rudder"]["flowCoef"][1] = aBoat.rudder.gammaR[1];
  aJsonRoot["rudder"]["maxSpeed"] = aBoat.rudder.rrMax;
  aJsonRoot["rudder"]["maxAngle"] = aBoat.rudder.deltaMax;
}

void BoatManager::ParsePropeller(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.prop.number = aJsonRoot["propeller"]["number"].asInt();
  aBoat.prop.spacing = aJsonRoot["propeller"]["spacing"].asFloat();
  aBoat.prop.diameter = aJsonRoot["propeller"]["diameter"].asFloat();                  
  aBoat.prop.forwardRotDir = aJsonRoot["propeller"]["forwardRotDir"].asString();            
  aBoat.prop.backwardEff = aJsonRoot["propeller"]["backwardEff"].asFloat();
  aBoat.prop.xp = aJsonRoot["propeller"]["longPosition"].asFloat();
}

void BoatManager::SetPropeller(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["propeller"]["number"] = aBoat.prop.number;
  aJsonRoot["propeller"]["spacing"] = aBoat.prop.spacing;
  aJsonRoot["propeller"]["diameter"] = aBoat.prop.diameter;
  aJsonRoot["propeller"]["thrustFactor"] = aBoat.prop.tFactor;
  aJsonRoot["propeller"]["longPosition"] = aBoat.prop.xp;
  aJsonRoot["propeller"]["nominalWake"] = aBoat.prop.w0fraction;
  aJsonRoot["propeller"]["k0"] = aBoat.prop.k0;
  aJsonRoot["propeller"]["k1"] = aBoat.prop.k1;
  aJsonRoot["propeller"]["k2"] = aBoat.prop.k2;  
  aJsonRoot["propeller"]["forwardRotDir"] = aBoat.prop.forwardRotDir;            
  aJsonRoot["propeller"]["backwardEff"] = aBoat.prop.backwardEff;

}

void BoatManager::ParseEngine(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.engine.number = aJsonRoot["engine"]["number"].asInt();
  aBoat.engine.brand = aJsonRoot["engine"]["brand"].asString();
  aBoat.engine.type = aJsonRoot["engine"]["type"].asString();
  aBoat.engine.power = aJsonRoot["engine"]["power"].asFloat();
  aBoat.engine.rpmMax = aJsonRoot["engine"]["rpmMax"].asFloat();
  aBoat.engine.fuelCons = aJsonRoot["engine"]["fuelCons"].asFloat();
}

void BoatManager::SetEngine(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["engine"]["number"] = aBoat.engine.number;
  aJsonRoot["engine"]["brand"] = aBoat.engine.brand;
  aJsonRoot["engine"]["type"] = aBoat.engine.type;
  aJsonRoot["engine"]["power"] = aBoat.engine.power;
  aJsonRoot["engine"]["rpmMax"] = aBoat.engine.rpmMax;
  aJsonRoot["engine"]["fuelCons"] = aBoat.engine.fuelCons;
}

void BoatManager::ParseThruster(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.thruster.hasBowThruster = aJsonRoot["thruster"]["bow"].asBool();
  aBoat.thruster.hasSternThruster = aJsonRoot["thruster"]["stern"].asBool();
  aBoat.thruster.brand = aJsonRoot["thruster"]["brand"].asString();
  aBoat.thruster.type = aJsonRoot["thruster"]["type"].asString();
  aBoat.thruster.power = aJsonRoot["thruster"]["power"].asFloat();
  aBoat.thruster.rpmMax = aJsonRoot["thruster"]["rpmMax"].asFloat();
  aBoat.thruster.fuelCons = aJsonRoot["thruster"]["fuelCons"].asFloat();
  aBoat.thruster.propDiam = aJsonRoot["thruster"]["propDiam"].asFloat();
  aBoat.thruster.tFactor = aJsonRoot["thruster"]["thrustFactor"].asFloat(); 
  aBoat.thruster.w0fraction = aJsonRoot["thruster"]["nominalWake"].asFloat();
  aBoat.thruster.k0 = aJsonRoot["thruster"]["k0"].asFloat();
  aBoat.thruster.k1 = aJsonRoot["thruster"]["k1"].asFloat();
  aBoat.thruster.k2 = aJsonRoot["thruster"]["k2"].asFloat();
  aBoat.thruster.forwardRotDir = aJsonRoot["thruster"]["forwardRotDir"].asString();
  aBoat.thruster.pos.xBow = aJsonRoot["thruster"]["pos"]["bow"]["x"].asFloat();
  aBoat.thruster.pos.xStern = aJsonRoot["thruster"]["pos"]["stern"]["x"].asFloat();
}

void BoatManager::SetThruster(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["thruster"]["bow"] = aBoat.thruster.hasBowThruster;
  aJsonRoot["thruster"]["stern"] = aBoat.thruster.hasSternThruster;
  aJsonRoot["thruster"]["brand"] = aBoat.thruster.brand;
  aJsonRoot["thruster"]["type"] = aBoat.thruster.type;
  aJsonRoot["thruster"]["power"] = aBoat.thruster.power;
  aJsonRoot["thruster"]["rpmMax"] = aBoat.thruster.rpmMax;
  aJsonRoot["thruster"]["fuelCons"] = aBoat.thruster.fuelCons;
  aJsonRoot["thruster"]["propDiam"] = aBoat.thruster.propDiam;
  aJsonRoot["thruster"]["thrustFactor"] = aBoat.thruster.tFactor; 
  aJsonRoot["thruster"]["nominalWake"] = aBoat.thruster.w0fraction;
  aJsonRoot["thruster"]["k0"] = aBoat.thruster.k0;
  aJsonRoot["thruster"]["k1"] = aBoat.thruster.k1;
  aJsonRoot["thruster"]["k2"] = aBoat.thruster.k2;
  aJsonRoot["thruster"]["forwardRotDir"] = aBoat.thruster.forwardRotDir;
  aJsonRoot["thruster"]["pos"]["bow"]["x"] = aBoat.thruster.pos.xBow;
  aJsonRoot["thruster"]["pos"]["stern"]["x"] = aBoat.thruster.pos.xStern;

}


void BoatManager::SetInitialSpeed(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["initialSpeed"][0] = 0;
  aJsonRoot["initialSpeed"][1] = 0;
  aJsonRoot["initialSpeed"][2] = 0;
}

void BoatManager::ParseSail(Boat& aBoat, Json::Value& aJsonRoot)
{
  aBoat.sails.number = aJsonRoot["sail"]["number"].asInt();
  aBoat.sails.type  = aJsonRoot["sail"]["type"].asString();
  aBoat.sails.size = aJsonRoot["sail"]["size"].asString();
    
  for (unsigned char i=0; i<4; i++)
    {
      aBoat.sails.sail[i].pos[0] = aJsonRoot["sail"]["pos"][i][0].asFloat();
      aBoat.sails.sail[i].pos[1] = aJsonRoot["sail"]["pos"][i][1].asFloat();
      aBoat.sails.sail[i].pos[2] = aJsonRoot["sail"]["pos"][i][2].asFloat();
    }
}

void BoatManager::SetSail(Boat& aBoat, Json::Value& aJsonRoot)
{
  aJsonRoot["sail"]["number"] = aBoat.sails.number;
  aJsonRoot["sail"]["type"] = aBoat.sails.type;
  aJsonRoot["sail"]["size"] = aBoat.sails.size;

  for (unsigned char i=0; i<4; i++)
    {
      aJsonRoot["sail"]["pos"][i][0] = aBoat.sails.sail[i].pos[0];
      aJsonRoot["sail"]["pos"][i][1] = aBoat.sails.sail[i].pos[1];
      aJsonRoot["sail"]["pos"][i][2] = aBoat.sails.sail[i].pos[2];
    }
}

std::vector<Boat> BoatManager::LoadBoats(const std::string& aFolderPath)
{
  std::vector<Boat> boats;

  for(const auto& dirEntry : fs::directory_iterator(aFolderPath))
    {
      if (!dirEntry.is_directory()) continue;
      
      fs::path boatFile = dirEntry.path() / "boat.json";
      if (!fs::exists(boatFile)) continue;

      std::ifstream file(boatFile);
      if (!file.is_open()) continue;

      Json::Value root;
      file >> root;

      if (root.isNull()) {
	std::cerr << "Erreur de parsing JSON" << std::endl;
      }

      Boat b;

      b.imgPath = dirEntry.path().string();
      b.filePath = boatFile.string();

      //General
      ParseGeneral(b, root);
      //Mesh
      ParseMesh(b, root);
      //DepthSounder
      ParseDepth(b, root);
      //GPS
      b.hasGPS = root["gps"]["number"].asBool();
      //RoT
      b.hasRateOfTurnIndicator = root["rotIndicator"]["number"].asBool();
      // Radar
      ParseRadar(b, root);
      //Physical
      ParsePhysical(b, root);
      //Rudder
      ParseRudder(b, root);
      //Propeller
      ParsePropeller(b, root);
      //Engine
      ParseEngine(b, root);
      //Thruster
      ParseThruster(b, root);
      //Sails
      ParseSail(b, root);
      //Hull
      ParseHull(b, root);
      //Light
      ParseLight(b, root);
      
      boats.push_back(b);
    }

  return boats;
}

bool BoatManager::SaveBoat(Boat& aBoat)
{
  Json::Value root;
  fs::path out;
  
  if (!aBoat.filePath.empty())
    {
      //Update path
      if(PATH_JSON_BOATS + aBoat.displayName  != aBoat.imgPath)
	{
	  fs::rename(aBoat.imgPath, PATH_JSON_BOATS + aBoat.displayName);
	  aBoat.filePath = PATH_JSON_BOATS + aBoat.displayName + "/boat.json";
	  aBoat.imgPath = PATH_JSON_BOATS + aBoat.displayName;
        }

      out = aBoat.filePath;

      EmpiricalShip empShip(aBoat);
      empShip.Process();

      //General
      SetGeneral(aBoat, root);
      //Initial Speed
      SetInitialSpeed(aBoat, root);
      //Physical
      SetPhysical(aBoat, root);
      //AddedMAss
      SetAddedMass(aBoat, root);
      //Hull
      SetHull(aBoat, root);
      //Light
      SetLight(aBoat, root);
      //Rudder
      SetRudder(aBoat, root);
      //Propeller
      SetPropeller(aBoat, root);
      //Engine
      SetEngine(aBoat, root);
      //Thruster
      SetThruster(aBoat, root);
      //Sails
      SetSail(aBoat, root);
      //Mesh
      SetMesh(aBoat, root);
      //Depth
      SetDepth(aBoat, root);
      //GPS
      root["gps"]["number"] = aBoat.hasGPS;
      //RoT
      root["rotIndicator"]["number"] = aBoat.hasRateOfTurnIndicator;
      //Radar
      SetRadar(aBoat, root);

    }
  else
    {
      fs::path dest = fs::path(PATH_JSON_BOATS + aBoat.displayName);
      fs::create_directories(dest);
       out = dest.string() + "/boat.json";
      fs::copy_file("boat_empty.json", out.string(), fs::copy_options::overwrite_existing);
      aBoat.filePath = out.string();
      aBoat.imgPath = dest.string();
      aBoat.imgName= aBoat.displayName + ".jpg";

      std::ifstream jsonFile(out);
      jsonFile >> root;
      SetGeneral(aBoat, root);
      jsonFile.close();
    }

  std::ofstream ofs(out);

  if (!ofs.is_open())
    {
      std::cerr << "Failed to open output file: " << out << std::endl;
      return false;
    }

  Json::StreamWriterBuilder w;
  std::unique_ptr<Json::StreamWriter> writer(w.newStreamWriter());
  writer->write(root, &ofs);
  ofs << std::endl;
 
  return true;
}


bool BoatManager::RemoveBoat(std::string aName)
{
  std::string dirBoatToRemove = PATH_JSON_BOATS + aName;
  
  for(const auto& dirEntry : fs::directory_iterator(PATH_JSON_BOATS))
    {
      if(dirEntry.path().string() == dirBoatToRemove)
	{
	  if(!dirEntry.is_directory())
	    {
	      return false;
	    }
	  else
	    {
	      fs::remove_all(dirEntry);
	      break;
	    }
	}
    }
  return true;
}
