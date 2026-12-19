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
					vim.env.NOTES_DIR or "~/Documents/Notes",
					"~/.config/",
				},
			},
		},
	},
})
require("telescope").load_extension("repo")
