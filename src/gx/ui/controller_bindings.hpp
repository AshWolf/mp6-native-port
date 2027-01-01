#pragma once

namespace mp6::ui {

class Pane;

/* Adds the Button Remapping rows to a settings chapter. */
void add_controller_bindings(Pane &list);

/* Changes whenever those rows have something new to show. */
unsigned controller_bindings_revision();

} // namespace mp6::ui
