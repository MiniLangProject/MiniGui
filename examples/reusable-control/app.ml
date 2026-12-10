package reusable_control_app

import "counter.gui.ml" as CounterView
import "counter.ml" as CounterHandlers

struct CounterComponent
  presentation,
end struct

function createCounterPresentation(app, host)
  return CounterView.create(app, host, "codeCounter", 0, 0)
end function

function onLoad(ui, event)
  component = CounterComponent(createCounterPresentation(ui.app, ui.componentHost))
  return component.presentation
end function

function onCount(ui, event)
  return CounterHandlers.onCount(ui, event)
end function
