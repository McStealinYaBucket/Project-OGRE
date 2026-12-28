/* RobloxStudio/SplineEditor.h -- October 2013. Starts from the March 2016 source; 2013 bytes decide what stays (wave 25). */

#pragma once

//this will make sure that we can use qt with boost (else moc compiler errors)
//without it, qt moc interprets 'rbx::signals::connection foo' as 'rbx::    signals:   :connection foo' and chokes to death
#ifndef QT_NO_KEYWORDS
#   define QT_NO_KEYWORDS
#endif

#include <QDialog>
#include <QTextDocument>
#include <QRegExp>
#include <QComboBox>
#include <QDockWidget>
#include "rbx/signal.h"
#include "G3D/Vector4.h"

class QLineEdit;
class QPushButton;
class QGroupBox;

class  SplineEditorCanvas;

struct SplineDef
{
    std::vector< G3D::Vector4 > pt; // .xy = point coordinates, .z = envelope, .w = point id
    float ymax; // max. allowed y-value for points, scales the plot based on this
};


class SplineEditor;





























































































class SplineEditorCanvas;































namespace RBX { class Instance; class NumberSequence; }
namespace RBX { namespace Reflection { class PropertyDescriptor; } }
namespace RBX { class DataModel; }

class SplineEditorAdapter;

























