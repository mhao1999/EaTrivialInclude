#ifndef EATRIVIAL_GLOBAL_H
#define EATRIVIAL_GLOBAL_H

#include <QtCore/qglobal.h>

#if defined(EATRIVIAL_LIBRARY)
#  define EATRIVIAL_EXPORT Q_DECL_EXPORT
#else
#  define EATRIVIAL_EXPORT Q_DECL_IMPORT
#endif

#endif // EATRIVIAL_GLOBAL_H
