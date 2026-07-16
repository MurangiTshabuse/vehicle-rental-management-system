#include "motorcycle.h"

Motorcycle::Motorcycle() : Vehicle()
{
    engineCapacityCC = 0;
}

Motorcycle::Motorcycle(QString id, QString brand, QString model, double pricePerDay, bool isRented,
                       int engineCapacityCC)
    : Vehicle(id, brand, model, pricePerDay, isRented)
{
    this->engineCapacityCC = engineCapacityCC;
}

int Motorcycle::getEngineCapacityCC() const
{
    return engineCapacityCC;
}

void Motorcycle::setEngineCapacityCC(int engineCapacityCC)
{
    this->engineCapacityCC = engineCapacityCC;
}

QString Motorcycle::typeName() const
{
    return "Motorcycle";
}

QString Motorcycle::toDisplayString() const
{
    return Vehicle::toDisplayString() +
           " | Type: Motorcycle" +
           " | Engine CC: " + QString::number(engineCapacityCC);
}

QString Motorcycle::toFileString() const
{
    return "Motorcycle|" +
           getId() + "|" +
           getBrand() + "|" +
           getModel() + "|" +
           QString::number(getPricePerDay()) + "|" +
           QString::number(getIsRented()) + "|" +
           QString::number(engineCapacityCC);
}
