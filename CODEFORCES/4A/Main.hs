module Main where

import Control.Applicative
import Control.Monad
import Control.Monad.ST
import Data.Array
import Data.Array.ST
import Data.Bits
import Data.ByteString.Builder
import Data.ByteString.Char8 (ByteString, pack, readInt, readInteger, unpack)
import qualified Data.ByteString.Char8 as BS
import Data.Char
import Data.Either
import Data.Foldable
import Data.Int
import Data.IntMap.Strict (IntMap)
import qualified Data.IntMap.Strict as IntMap
import Data.IntSet (IntSet)
import qualified Data.IntSet as IntSet
import Data.List
import Data.Map.Strict (Map, fromListWith, insertWith, keys, keysSet)
import qualified Data.Map.Strict as Map
import Data.Maybe
import Data.Ord
import Data.Ratio
import Data.Sequence (Seq, ViewL (..), ViewR (..), viewl, viewr, (<|), (><), (|>))
import qualified Data.Sequence as Seq
import Data.Set (Set, isSubsetOf, powerSet)
import qualified Data.Set as Set
import Data.Text (Text)
import qualified Data.Text as Text
import Data.Tuple
import Data.Word
import GHC.Exts (IsList (fromList))
import System.IO

main :: IO ()
main = do
    input <- BS.getContents
    case readInt (BS.dropWhile isSpace input) of
        Just (w, _)
            | w > 2 && even w -> hPutBuilder stdout (string7 "YES\n")
            | otherwise -> hPutBuilder stdout (string7 "NO\n")
        Nothing -> pure ()
