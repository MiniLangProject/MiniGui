package reusable_control_counter

import MiniGuiLib.minigui as MiniGui

function onCount(ui, event)
  count = toNumber(MiniGui.Control.getText(event.sender))
  MiniGui.Control.setText(event.sender, str(count + 1))
  return 0
end function
