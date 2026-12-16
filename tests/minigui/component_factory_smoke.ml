import MiniGuiLib.minigui as MiniGui
import "counter.gui.ml" as Counter
import "counter_caption.gui.ml" as CounterCaption

function main(args)
  app = MiniGui.Application.create()
  if typeof(app) == "error" then return 1 end if
  win = MiniGui.Window.create(app, "main", "Control factory smoke test", 600, 240)
  left = Counter.create(app, win, "left", 10, 15)
  right = Counter.create(app, win, "right", 270, 20)
  if left is void or right is void then return 2 end if
  if left.handle == right.handle or left.parent.handle != win.handle then return 3 end if
  if left.id != "left" or right.id != "right" or right.x != 270 or right.y != 20 then return 4 end if
  if left.width != 240 or left.height != 125 then return 5 end if
  leftButton = void
  rightButton = void
  for each control in app.controls
    if control.id == "left_countButton" then leftButton = control end if
    if control.id == "right_countButton" then rightButton = control end if
  end for
  if leftButton is void or rightButton is void then return 6 end if
  if leftButton.parent.handle != left.handle or rightButton.parent.handle != right.handle then return 7 end if
#if TARGET_OS == "windows"
  if MiniGui.Events.dispatchClickByHandle(app, leftButton.handle, 0) == false then return 8 end if
#else
  MiniGui.Events._emit(app, leftButton, "click", false, true)
#endif
  if MiniGui.Control.getText(leftButton) != "1" then return 9 end if
  if MiniGui.Control.getText(rightButton) != "0" then return 10 end if
  caption = CounterCaption.create(app, win, "caption", 15, 150)
  if caption is void then return 11 end if
  if caption.kind != "Label" or MiniGui.Control.getText(caption) != "Reusable counter" then return 12 end if
  beforeRemoval = len(app.controls)
  if MiniGui.Control.destroyTree(app, left) == false then return 13 end if
  if left.handle != 0 or leftButton.handle != 0 or len(app.controls) != beforeRemoval - 3 then return 14 end if
#if TARGET_OS == "windows"
  if MiniGui.Events.dispatchClickByHandle(app, rightButton.handle, 0) == false then return 15 end if
#else
  MiniGui.Events._emit(app, rightButton, "click", false, true)
#endif
  if MiniGui.Control.getText(rightButton) != "1" then return 16 end if
  MiniGui.Window.close(win)
  MiniGui.Application.dispose(app)
  return 0
end function
