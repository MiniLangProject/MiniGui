// SPDX-License-Identifier: Apache-2.0
import MiniGuiLib.minigui as Gui

function failOnIdle(context)
  return error(9001, "Injected modal callback error")
end function

function closeOnIdle(dialog)
  return Gui.Dialog.close(dialog, "ok")
end function

function main(args)
  app = Gui.Application.create()
  owner = Gui.Window.create(app, "owner", "MiniGui modal recovery", 480, 320)
  Gui.Window.show(owner)
  failed = Gui.Dialog.createCustom(app, "failed", "Callback failure", 320, 220, true, true)
  outcome = try(Gui.Dialog.showModal(failed, owner, failOnIdle))
  if typeof(outcome) != "error" or outcome.code != 9001 then return error(9002, "Modal callback error was not returned") end if
#if TARGET_OS == "windows"
  if not Gui.IsWindowEnabled(owner.handle) then return error(9003, "The owner stayed disabled") end if
#endif
  Gui.Dialog.disposeCustom(failed)

  next = Gui.Dialog.createCustom(app, "next", "Next dialog", 320, 220, true, true)
  result = Gui.Dialog.showModal(next, owner, closeOnIdle, next)
  Gui.Dialog.disposeCustom(next)
  Gui.Application.dispose(app)
  if result != "ok" then return error(9004, "The next dialog did not close normally") end if
  print "Modal recovery passed"
  return 0
end function
