// SPDX-License-Identifier: Apache-2.0
// Both desktop targets expose the suggested-path file dialog used by CrypTool 2.
// The functions are never executed: resolving Dialog.fileWithPath is the check.
import MiniGuiLib.minigui as Gui

function fileDialogCapability(app)
  return Gui.Dialog.fileWithPath(app, "Open", "Text files (*.txt)|*.txt", false, "", "txt")
end function

// An owner-drawn surface window has no MiniGui application to own a dialog.
function fileDialogWithoutApplication()
  return Gui.Dialog.fileWithPath(void, "Save", "All files (*.*)|*.*", true, "workspace", "cwm")
end function

print "PASS: Dialog.fileWithPath is available"
