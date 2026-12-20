#pragma once
#include "History.h"

template<typename T>
Change::Target RecordChange<T>::target() const { return target_of(record); }

template<typename T>
void RecordChange<T>::undo(UndoContext& context) const { undo_record(record, previous, had_previous, category_id, context); }
