module Main where

import Data.ByteString.Builder (Builder, hPutBuilder, intDec)
import Data.ByteString.Char8 qualified as BS
import Data.Char (isSpace)
import System.IO (stdout)

nextInt :: BS.ByteString -> Maybe (Int, BS.ByteString)
nextInt = BS.readInt . BS.dropWhile isSpace

main :: IO ()
main = do
    input <- BS.getContents
    let result = case nextInt input of
            Just (n, _) -> intDec n
            Nothing    -> mempty
    hPutBuilder stdout result
