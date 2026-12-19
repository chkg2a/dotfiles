-- An explicitly configured vault may be on an unmounted drive.
local path = vim.env.NOTES_DIR
if not path or path == "" then
	path = "~/Documents/Notes"
end

local notes = { path = vim.fs.normalize(path) }

function notes.available()
	return vim.fn.isdirectory(notes.path) == 1
end

return notes
