vim.cmd [[
set cin aw nu rnu cul ic scs sb spr udf nowrap et
set ts=4 sw=4 mouse=a path+=**
]]

vim.cmd [[ cabbrev Hash w !cpp -dD -P -fpreprocessed \| tr -d '[:space:]' \| md5sum \| cut -c-6 ]]
