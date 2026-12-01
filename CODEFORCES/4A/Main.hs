module Main where

import Data.ByteString.Builder (Builder, hPutBuilder, string7)
import qualified Data.ByteString.Char8 as BS
import Data.Char (isSpace)
import System.IO (stdout)

nextInt :: BS.ByteString -> Maybe (Int, BS.ByteString)
nextInt = BS.readInt . BS.dropWhile isSpace

solve :: BS.ByteString -> Builder
solve input = case nextInt input of
    Just (w, _)
        | w > 2 && even w -> string7 "YES\n"
        | otherwise -> string7 "NO\n"
    Nothing -> mempty

main :: IO ()
main = BS.getContents >>= hPutBuilder stdout . solve
