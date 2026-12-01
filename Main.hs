module Main where

import Data.ByteString.Builder (Builder, hPutBuilder)
import qualified Data.ByteString.Char8 as BS
import Data.Char (isSpace)
import System.IO (stdout)

-- Read the next whitespace-delimited integer and return the remaining input.
nextInt :: BS.ByteString -> Maybe (Int, BS.ByteString)
nextInt = BS.readInt . BS.dropWhile isSpace

solve :: BS.ByteString -> Builder
solve _ = mempty

main :: IO ()
main = BS.getContents >>= hPutBuilder stdout . solve
