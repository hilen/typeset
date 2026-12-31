#pragma once
#include "typeset_bindings.h"
int32_t ts_columns(uint32_t);
bool ts_complex_break(uint32_t);
bool ts_separator_break(uint32_t, uint32_t);
void ts_decoration_metrics(const uint8_t *, size_t, float, float *, size_t);
float ts_start_bearing(const uint8_t *, size_t, uint32_t, float);
int32_t ts_family(TsFont, uint8_t *, size_t);
