local notes = require("config.notes")

require("telescope").setup({
	defaults = {
		file_ignore_patterns = {
			"^%.",
			"assets/",
		},
    preview = {
      treesitter = false,
    },
	},
	extensions = {
		repo = {
			list = {
				fd_opts = {
					"--no-ignore-vcs",
				},
				search_dirs = {
					"~/Projects",
					"~/.local/share/clone",
					"~/.config/",
					notes.available() and notes.path or nil,
				},
			},
		},
	},
})
require("telescope").load_extension("repo")
