vim.cmd [[
set cin aw nu rnu cul ic scs sb spr udf nowrap et
set ts=4 sw=4 mouse=a shm+=sI fcs=eob:\  scl=yes path+=** completeopt+=menuone,noselect
]]

vim.cmd [[ cabbrev Hash w !cpp -dD -P -fpreprocessed \| tr -d '[:space:]' \| md5sum \| cut -c-6 ]]
--------------------------------------------------------------------------------------------------
vim.opt.guicursor = ""
vim.pack.add { "https://github.com/neovim/nvim-lspconfig" }
vim.lsp.enable { "ty", "clangd", "jdtls", "hls"}
