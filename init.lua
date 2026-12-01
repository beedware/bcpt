vim.cmd [[
set cin aw nu rnu cul ic scs sb spr udf nowrap et
set ts=4 sw=4 mouse=a shm+=sI fcs=eob:\  scl=yes path+=** completeopt+=menuone,noselect
]]

vim.cmd [[ cabbrev Hash w !cpp -dD -P -fpreprocessed \| tr -d '[:space:]' \| md5sum \| cut -c-6 ]]
----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
vim.g.mapleader = " "
vim.g.netrw_banner = 0
vim.opt.guicursor:append "t:block-blinkon0"

vim.pack.add {
  "https://github.com/neovim/nvim-lspconfig",
  "https://github.com/nvim-treesitter/nvim-treesitter",
  "https://github.com/NeogitOrg/neogit",
  "https://github.com/miikanissi/modus-themes.nvim",
  "https://github.com/mfussenegger/nvim-dap", "https://github.com/mfussenegger/nvim-dap-python", "https://github.com/mfussenegger/nvim-jdtls", { src = "https://github.com/igorlfs/nvim-dap-view", version = vim.version.range("1.*") },
}

require("modus-themes").setup({ styles = { comments = { italic = false }, keywords = { italic = false } } })

vim.cmd.colorscheme "modus"

local clangd = vim.lsp.config.clangd
vim.lsp.config("clangd_cpp", vim.tbl_deep_extend("force", clangd, {
  filetypes = { "cpp", "cpp.doxygen" },
  init_options = { fallbackFlags = { "-std=gnu++23" } },
}))
vim.lsp.config("clangd", {
  filetypes = { "c", "c.doxygen" },
  init_options = { fallbackFlags = { "-x", "c", "-std=gnu23" } },
})

local java_debug_jar = vim.env.JAVA_DEBUG_JAR
local java21_home = vim.env.JAVA21_HOME
if not java21_home and vim.env.JAVA_HOME then
  local release = vim.env.JAVA_HOME .. "/release"
  if vim.fn.filereadable(release) == 1 then
    for _, line in ipairs(vim.fn.readfile(release)) do
      if line:match('^JAVA_VERSION="21[."]') then
        java21_home = vim.env.JAVA_HOME
        break
      end
    end
  end
end
local java_settings = java21_home and {
  java = {
    configuration = {
      runtimes = { { name = "JavaSE-21", path = java21_home, default = true } },
    },
  },
}
vim.lsp.config("jdtls", {
  init_options = {
    bundles = java_debug_jar and { vim.fn.expand(java_debug_jar) } or {},
    settings = java_settings or nil,
  },
  settings = java_settings or nil,
})

vim.lsp.config("ty", {
  settings = {
    ty = {
      configuration = {
        environment = { ["python-version"] = "3.11" },
      },
    },
  },
})

vim.lsp.config("hls", {
  root_dir = function(bufnr, on_dir)
    local file = vim.api.nvim_buf_get_name(bufnr)
    if file ~= "" then
      on_dir(vim.fs.dirname(file))
    end
  end,
})

vim.lsp.enable {
  "clangd",
  "clangd_cpp",
  "hls",
  "jdtls",
  "ty",
}
vim.api.nvim_create_autocmd("LspAttach", {
  callback = function(event)
    vim.keymap.set("n", "gd", vim.lsp.buf.definition, {
      buffer = event.buf,
      desc = "Go to definition",
    })
    local client = vim.lsp.get_client_by_id(event.data.client_id)
    if client and client.name == "jdtls" and java_debug_jar then
      require("jdtls").setup_dap({ hotcodereplace = "auto" })
    end
  end,
})

local dap = require "dap"
local dapview = require "dap-view"

dapview.setup({
  winbar = {
    default_section = "scopes",
    controls = { enabled = true },
  },
  windows = { terminal = { size = 0.40, position = "right" } },
  auto_toggle = true,
})

dap.adapters.codelldb = {
  type = "server",
  port = "${port}",
  executable = {
    command = vim.env.CODELLDB or "codelldb",
    args = { "--port", "${port}" },
  },
}
for _, language in ipairs { "c", "cpp" } do
  dap.configurations[language] = {
    {
      name = "Launch executable",
      type = "codelldb",
      request = "launch",
      program = function()
        local path = vim.fn.input("Executable: ", vim.fn.getcwd() .. "/", "file")
        return path ~= "" and vim.fn.fnamemodify(path, ":p") or dap.ABORT
      end,
      cwd = "${workspaceFolder}",
      stopOnEntry = false,
      terminal = "integrated",
    },
  }
end

dap.adapters.hdb = {
  type = "server",
  host = "127.0.0.1",
  port = "${port}",
  executable = {
    command = "env",
    args = { "DAP_HOST=127.0.0.1", "DAP_PORT=${port}", "hdb", "server", "--port", "${port}" },
  },
}
dap.configurations.haskell = {
  {
    name = "Debug current Haskell file",
    type = "hdb",
    request = "launch",
    projectRoot = "${fileDirname}",
    entryFile = "${fileBasename}",
    entryPoint = "main",
  },
}

require("dap-python").setup(vim.env.DEBUGPY_PYTHON or "python3")

vim.keymap.set("n", "<Right>", dap.step_into, { desc = "Debug: step into" })
vim.keymap.set("n", "<Down>", dap.step_over, { desc = "Debug: step over" })
vim.keymap.set("n", "<Left>", dap.step_out, { desc = "Debug: step out" })
vim.keymap.set("n", "<Up>", dap.restart_frame, { desc = "Debug: restart frame" })
vim.keymap.set("n", "<leader>db", dap.toggle_breakpoint, { desc = "Debug: toggle breakpoint" })
vim.keymap.set("n", "<leader>dr", dap.continue, { desc = "Debug: run or continue" })
vim.keymap.set("n", "<leader>dt", dap.terminate, { desc = "Debug: terminate session" })
vim.keymap.set("n", "<leader>dw", dapview.add_expr, { desc = "Debug: add watch expression" })
vim.keymap.set({ "n", "v" }, "<leader>dk", dapview.hover, { desc = "Debug: hover value" })
vim.keymap.set("n", "<leader>dv", dapview.virtual_text_toggle, { desc = "Debug: toggle virtual text" })
vim.keymap.set("n", "<leader>du", dapview.toggle, { desc = "Debug: toggle UI" })

local treesitter_languages = {
  "c",
  "cpp",
  "haskell",
  "java",
  "python",
  "nix",
}
local function start_treesitter(buf)
  local lang = vim.treesitter.language.get_lang(vim.bo[buf].filetype)
  if lang and vim.treesitter.language.add(lang) then
    vim.treesitter.start(buf, lang)
  end
end

vim.api.nvim_create_autocmd("FileType", {
  pattern = treesitter_languages,
  callback = function(event)
    start_treesitter(event.buf)
  end,
})

require("nvim-treesitter").install(treesitter_languages):await(vim.schedule_wrap(function()
  for _, buf in ipairs(vim.api.nvim_list_bufs()) do
    if vim.api.nvim_buf_is_loaded(buf) and vim.tbl_contains(treesitter_languages, vim.bo[buf].filetype) then
      start_treesitter(buf)
    end
  end
end))

vim.keymap.set("n", "<leader>gg", ":Neogit<CR>", { desc = "Show neogit" })

vim.api.nvim_create_autocmd("TextYankPost", {
  group = vim.api.nvim_create_augroup("HighlightYank", { clear = true }),
  callback = function()
    vim.hl.on_yank({ higroup = "IncSearch", timeout = 200 })
  end,
})
