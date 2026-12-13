#include "HAuthAction.h"
#include <qvector2d.h>
#include <qdatastream.h>

QString HAuthAction::toString()
{
    QString outString = "Timestamp:" + QString::number(strokeEndTimestamp) + ";SP:";

    for (QVector2D &meowPoint : strokePoints) 
    {
        outString += QString::number(meowPoint.x()) + "," + QString::number(meowPoint.y()) + ";";
    }

    outString += "SPC:";
    
    for (QVector2D &meowPoint : strokePointsCanvasspace) {
        outString += QString::number(meowPoint.x()) + "," + QString::number(meowPoint.y()) + ";";
    }

    return outString;
}

QByteArray HAuthAction::HAuthListToByteArray(QList<HAuthAction> hauthList)
{
    QByteArray returnArray;

    //We need to do this with a data stream to correctly convert the data type to byte
    QDataStream out(&returnArray, QIODevice::WriteOnly);
    
    // Go through array
    // First we save the length of the array. I.e how many HAuthActions there are in the entire list
    out << static_cast<qint32>(hauthList.count());

    // Then we go through each array and do the same there
    for (HAuthAction &action : hauthList) {


        // Save the timestamp of the action
        out << static_cast<qint64>(action.strokeEndTimestamp);

        // Then save the length of the action arrays
        out << action.strokePoints;
        out << action.strokePointsCanvasspace;
    }

    return returnArray;
}

QList<HAuthAction> HAuthAction::HAuthListFromByteArray(QByteArray *byteArray)
{
    //Construct the QList
    QList<HAuthAction> returnList;

    //Sanity check
    if (!byteArray || byteArray->isEmpty()) 
    {
        return returnList;
    }

    // We do the same stream thingy
    QDataStream in(*byteArray);

    //We just the the same operation as the saving into byte array but reversed
    //First we get the amount of indices that are in the top level qlist
    qint32 listCount = 0;
    in >> listCount;

    //Then go through the list with the list count
    //During the time that we go through the list we keep count of what index we're at
    int byteArrayIndex = sizeof(listCount);

    //Instead of the (previous convoluted code) we just do this
    for (qint32 i = 0; i < listCount && in.status() == QDataStream::Ok; i++) 
    {
        // Construct new HAuthAction
        HAuthAction authAct;

        // Grab timestamp
        qint64 timestamp = 0;
        in >> authAct.strokeEndTimestamp;

        //Now we can easily reconstruct the stroke points using the data stream :)
        in >> authAct.strokePoints;
        in >> authAct.strokePointsCanvasspace;

        //And then we just write this to the Hauth action list
        returnList.append(authAct);
    }

    return returnList;
}